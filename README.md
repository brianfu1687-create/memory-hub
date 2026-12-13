# Memory Hub

**A six-color E Ink photo frame that two friends open together.**

I wanted to bring a familiar moment to the dinner table. One friend asks, “Remember this?” and the other fills in a detail they had forgotten. How could a photo start that conversation while both phones stay in pockets?

Before meeting, each friend chooses a few photos on their phone. At the table, they place their NFC charms on the same tray. The frame opens the album they share. Either person can turn the page with a button or close the album by picking up their charm.

[See the eight-step walkthrough](08-sync.md#eight-checks-on-the-assembled-prototype) · [Explore the NFC experiment](2026-12-13-pn532/README.md) · [Browse the test code](2026-12-13-pn532/firmware/)

## What changed during prototyping

- **One charm keeps the screen on standby.** I skipped an intermediate “waiting for a friend” screen because every full-color refresh takes time. When the second charm arrives, the frame goes straight to the first photo.
- **One missed scan pauses the buttons.** The reader sometimes lost sight of a stationary charm. I gave it two more scans to recover before closing the album.
- **The last complete album stays on the frame.** I tested browsing on a power bank after syncing. Friends can leave the computer behind once the photos are on the device.

## Development log

| December 2026 | Design question | What I tested |
|---|---|---|
| Dec 7 | [01 · Did the display actually refresh?](01-display.md) | Color bars, text, and a photo sent from a phone |
| Dec 7 | [02 · Can six colors preserve a familiar face?](02-color.md) | Color matching and dithering on the same portrait |
| Dec 7 | [03 · Does the reader recognize a returning charm?](03-tag.md) | Removal and repeat reads with two tag types |
| Dec 12 | [04 · Can the phone stay in a pocket?](04-album.md) | Physical controls and 20 photos retained after a restart |
| Dec 13 | [05 · Can one reader detect two charms at once?](2026-12-13-pn532/README.md) | Both tags detected in 80 consecutive scans at one fixed position |
| Dec 13 | [06 · When should the frame show a photo?](06-hub.md) | Standby, opening, page turns, and closing |
| Dec 13 | [07 · Who controls a shared photo?](07-companion.md) | Uploads, editing permissions, and album boundaries |
| Dec 13 | [08 · How do photos reach the table?](08-sync.md) | Eight integration checks and a separate power bank trial |

## Scope

These notes document **prototype V2.3**. I tested the hardware and software together. Whether the photos help friends start or sustain a conversation remains an open question for a study with participants.

The prototype uses an ESP32-S3-Pico-M, a 3.7-inch E6 display, a PN532 V3 reader, and an ST003 button module. This repository includes the standalone dual-tag experiment. The full frame firmware, companion app, personal photos, tag IDs, and network credentials are outside this release.
