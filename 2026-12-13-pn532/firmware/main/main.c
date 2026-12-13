#include <stdint.h>
#include "selftest.h"
#include <string.h>

#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "pn532_dual";

static esp_err_t read_frame(i2c_master_dev_handle_t dev, uint8_t *frame, size_t len)
{
    for (int attempt = 0; attempt < 40; ++attempt) {
        uint8_t status = 0;
        esp_err_t err = i2c_master_receive(dev, &status, 1, 100);
        if (err == ESP_OK && (status & 1)) {
            return i2c_master_receive(dev, frame, len, 100);
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    return ESP_ERR_TIMEOUT;
}

static esp_err_t exchange(i2c_master_dev_handle_t dev, const uint8_t *cmd,
                          size_t cmd_len, uint8_t *reply, size_t capacity,
                          size_t *payload_len)
{
    uint8_t frame[16] = {0, 0, 0xff, cmd_len + 1, -(cmd_len + 1), 0xd4};
    memcpy(frame + 6, cmd, cmd_len);
    uint8_t sum = 0xd4;
    for (size_t i = 0; i < cmd_len; ++i) {
        sum += cmd[i];
    }
    frame[6 + cmd_len] = -sum;
    esp_err_t err = i2c_master_transmit(dev, frame, cmd_len + 8, 200);
    if (err != ESP_OK) {
        return err;
    }

    const uint8_t expected_ack[] = {0, 0, 0xff, 0, 0xff, 0};
    uint8_t ack[7];
    err = read_frame(dev, ack, sizeof(ack));
    if (err != ESP_OK) {
        return err;
    }
    if (!(ack[0] & 1) || memcmp(ack + 1, expected_ack, sizeof(expected_ack))) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    err = read_frame(dev, reply, capacity);
    if (err != ESP_OK) {
        return err;
    }
    const size_t len = reply[4];
    if (!(reply[0] & 1) || reply[1] != 0 || reply[2] != 0 || reply[3] != 0xff ||
        len < 2 || len + 8 > capacity || (uint8_t)(len + reply[5]) != 0 ||
        reply[6] != 0xd5 || reply[7] != cmd[0] + 1) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    sum = 0;
    for (size_t i = 6; i <= 6 + len; ++i) {
        sum += reply[i];
    }
    if (sum || reply[7 + len] != 0) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *payload_len = len - 2;
    return ESP_OK;
}

static esp_err_t field(i2c_master_dev_handle_t dev, bool on)
{
    const uint8_t cmd[] = {0x32, 0x01, on ? 1 : 0};
    uint8_t reply[12];
    size_t len;
    esp_err_t err = exchange(dev, cmd, sizeof(cmd), reply, sizeof(reply), &len);
    if (err == ESP_OK && len != 0) err = ESP_ERR_INVALID_RESPONSE;
    return err;
}

static void poll_tags(i2c_master_dev_handle_t dev)
{
    const uint8_t sam[] = {0x14, 0x01, 0x14, 0x00};
    const uint8_t retries[] = {0x32, 0x05, 0xff, 0x01, 0x01};
    const uint8_t scan[] = {0x4a, 0x02, 0x00}; // Up to two Type A tags.
    uint8_t reply[96];
    size_t len;
    esp_err_t err = exchange(dev, sam, sizeof(sam), reply, sizeof(reply), &len);
    if (err == ESP_OK) {
        err = exchange(dev, retries, sizeof(retries), reply, sizeof(reply), &len);
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Reader setup failed: %s", esp_err_to_name(err));
        return;
    }

    ESP_LOGI(TAG, "Ready. RF-cycle V2. MaxTg=2, ISO14443-A. Place A, then add B.");
    filter_t f={0};
    scan_t prev={0};
    unsigned rounds=0, counts[3]={0}, errors=0;
    bool valid_prev=false;
    while (true) {
        scan_t s={0};
        const char *stage="RF off";
        err=field(dev,false);
        if (err==ESP_OK) {
            vTaskDelay(pdMS_TO_TICKS(50));
            stage="RF on";
            err=field(dev,true);
        }
        if (err==ESP_OK) {
            vTaskDelay(pdMS_TO_TICKS(30));
            stage="Scan";
            err=exchange(dev,scan,sizeof(scan),reply,sizeof(reply),&len);
        }
        bool valid=err==ESP_OK && parse_type_a(reply+8,len,&s);
        if (!valid) {
            errors++;
            if (!rounds || valid_prev)
                ESP_LOGW(TAG,"%s failed: %s",stage,err==ESP_OK ? "invalid payload" : esp_err_to_name(err));
        } else {
            counts[s.count]++;
            if (!valid_prev || !same_scan(&s,&prev)) {
                ESP_LOGI(TAG,"NbTg=%u",(unsigned)s.count);
                for (unsigned i=0;i<s.count;i++) {
                    const tag_t *t=&s.tags[i];
                    ESP_LOGI(TAG,"Tg=%u UID (%u bytes)",(unsigned)t->tg,(unsigned)t->len);
                    ESP_LOG_BUFFER_HEX(TAG,t->uid,t->len);
                }
            }
            prev=s;
        }
        valid_prev=valid;
        switch(update_pair(&f,valid ? &s : NULL)) {
        case ENTER: ESP_LOGI(TAG,"PAIR STABLE"); break;
        case HOLD: ESP_LOGW(TAG,"PAIR HOLD"); break;
        case RESUME: ESP_LOGI(TAG,"PAIR RESUMED"); break;
        case EXIT: ESP_LOGI(TAG,"PAIR EXIT"); break;
        default: break;
        }
        if (++rounds==20) {
            ESP_LOGI(TAG,"RF-cycle V2 | 20 scans: empty=%u single=%u dual=%u errors=%u",
                     counts[0],counts[1],counts[2],errors);
            rounds=errors=0;
            memset(counts,0,sizeof counts);
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}
void app_main(void)
{
    if (!dual_selftest()) {
        ESP_LOGE(TAG,"Parser self-test failed");
        return;
    }
    ESP_LOGI(TAG,"Parser self-test OK (synthetic frames)");
    const i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = GPIO_NUM_17,
        .scl_io_num = GPIO_NUM_18,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    const i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x24,
        .scl_speed_hz = 100000,
        .scl_wait_us = 20000,
    };
    i2c_master_bus_handle_t bus;
    i2c_master_dev_handle_t dev;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus));
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev_config, &dev));

    // GetFirmwareVersion (0x02), including the normal-frame checksums.
    const uint8_t command[] = {0, 0, 0xff, 2, 0xfe, 0xd4, 2, 0x2a, 0};
    const uint8_t expected_ack[] = {0, 0, 0xff, 0, 0xff, 0};
    const uint8_t response_header[] = {0, 0, 0xff, 6, 0xfa, 0xd5, 3, 0x32};
    uint8_t ack[1 + sizeof(expected_ack)];
    uint8_t reply[14];

    ESP_LOGI(TAG, "Checking PN532 at I2C 0x24, SDA=17 SCL=18");
    vTaskDelay(pdMS_TO_TICKS(100));
    esp_err_t err = i2c_master_transmit(dev, command, sizeof(command), 200);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "I2C command write failed: %s", esp_err_to_name(err));
        return;
    }
    err = read_frame(dev, ack, sizeof(ack));
    if (err != ESP_OK || !(ack[0] & 1) ||
        memcmp(ack + 1, expected_ack, sizeof(expected_ack)) != 0) {
        ESP_LOGE(TAG, "No valid PN532 command ACK: %s", esp_err_to_name(err));
        return;
    }
    err = read_frame(dev, reply, sizeof(reply));
    if (err != ESP_OK || !(reply[0] & 1) ||
        memcmp(reply + 1, response_header, sizeof(response_header)) != 0) {
        ESP_LOGE(TAG, "No valid PN532 firmware response: %s", esp_err_to_name(err));
        return;
    }
    uint8_t checksum = 0;
    for (size_t i = 6; i <= 12; ++i) {
        checksum += reply[i];
    }
    if (checksum != 0 || reply[13] != 0) {
        ESP_LOGE(TAG, "PN532 firmware response checksum or postamble mismatch");
        return;
    }
    ESP_LOGI(TAG, "PN532 firmware %u.%u - I2C OK", reply[9], reply[10]);
    poll_tags(dev);
}
