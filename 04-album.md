[Memory Hub](README.md) · Development log 04 of 08 · December 12, 2026

# Can the phone stay in a pocket?

I filled all 20 photo slots from a mobile browser, disconnected the phone from Wi-Fi, and kept browsing with the physical buttons. Then I disconnected power from the board. When it restarted, I could still page through the album.

## Mapping the buttons

In the first bench test, pressing a button pulled its signal low. Releasing it brought the signal high again. With a 30 ms debounce interval, I saw one `PRESSED` and one `RELEASED` event per press on all three buttons. When I changed the wiring, I updated the firmware to match.

| Button | Initial pin | Offline album pin | Action in this test |
|---|---|---|---|
| Red K1 | GP1 | GP5 | Previous photo |
| Yellow K2 | GP2 | GP4 | Random photo |
| Green K3 | GP4 | GP2 | Next photo |

I later left the yellow button unassigned in the two-charm version.

## Fitting 20 photos on the board

The phone prepared each image for the six-color panel and rotated it 180° to match the upside-down display mounting. Each 192 KiB slot held a display image, a preview, and integrity data. Together, the 20 slots occupied 3.75 MiB of a 4 MiB partition.

A full refresh takes time. If someone pressed Next three times while the screen was busy, I wanted the frame to skip directly to their final choice. The firmware therefore keeps only the latest pending request.

This test covered storage and navigation. At this stage, browsing did not yet require a pair of charms.

[Next · Can one reader detect two charms at once?](2026-12-13-pn532/README.md)
