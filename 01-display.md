[Memory Hub](README.md) · Development log 01 of 08 · December 7, 2026

# Did the display actually refresh?

When I reconnected the display, the last photo was still there. The serial monitor listed the right display controller and pins. A minute later, it reported `BUSY timeout`. The old image had made a disconnected screen look like a working one.

I had connected the display’s power lead to GND. After moving it to 3V3 OUT, I saw six fresh bands of green, blue, red, yellow, white, and black. I kept that first color-bar program as a quick way to check the screen without a phone or network.

## Testing one component at a time

1. **Controller.** I flashed Hello World and checked the chip and core information in the serial monitor.
2. **Display.** I used the JD7601 controller to drive the 480 × 720 E6 panel. I recorded the six signal connections so I could check them after reassembly.
3. **Phone upload.** The board kept restarting when I ran the photo application. The boot log pointed to external memory initialization. After I switched the PSRAM setting from Octal to Quad, I connected my phone to the board’s Wi-Fi hotspot and sent text and a photo through the browser. Both appeared on the display.

| Display signal | BUSY | CS | DC | RST | SDA (data) | CLK |
|---|---|---|---|---|---|---|
| ESP32-S3 pin | GP11 | GP12 | GP13 | GP14 | GP15 | GP16 |

I used [lanyangyin’s six-color JD7601 project](https://github.com/lanyangyin/esp32c3supermini-JD7601-37-E6-480x720) to check the display sequence. The table shows the wiring on my S3 prototype.

[Next · Can six colors preserve a familiar face?](02-color.md)
