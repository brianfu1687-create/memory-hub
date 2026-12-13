[Memory Hub](README.md) · Development log 03 of 08 · December 7, 2026

# Does the reader recognize a returning charm?

I disconnected the display and tested one PN532 reader on its own. The first I²C write returned `ESP_ERR_INVALID_STATE`. I traced the ground wire to GP8, moved it to GND, and checked the switches. The serial monitor then reported `PN532 firmware 1.6 - I2C OK`.

On my V3 module, switch 1 was ON and switch 2 was OFF for I²C. I connected VCC to 3V3 OUT, SDA to GP17, and SCL to GP18. The reader address was `0x24`.

## One tag at a time

| Action | Serial observation |
|---|---|
| Place a blue key fob on the reader | A 4-byte unique identifier (UID) appeared. |
| Remove the fob and place a sticker on the reader | The reader reported removal, then a 7-byte UID. |
| Remove the sticker and put it back | The same 7-byte UID appeared again. |

This gave me a way to recognize a returning tag. A UID alone cannot establish who is holding it. The next question was whether the reader could detect [two different tags in a single scan](2026-12-13-pn532/README.md).

[Next · Can the phone stay in a pocket?](04-album.md)
