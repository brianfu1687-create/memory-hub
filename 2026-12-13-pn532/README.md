[Memory Hub](../README.md) · Development log 05 of 08 · December 13, 2026

# Can one reader detect two charms at once?

The first time the serial monitor printed `NbTg=2`, I thought I had solved the problem. Both stickers stayed still, yet the next scan sometimes detected just one. Soon the reader reported an empty tray for 20 scans in a row. If every scan controlled the screen directly, a photo could disappear while both friends were still looking at it.

## Is the second sticker causing the problem?

I removed one sticker. The reader detected the remaining sticker once, then repeatedly reported an empty tray. That gave me a simpler experiment. I kept the reader and wiring unchanged and varied how each scan started.

| Version | Scan sequence | Observation with stationary tags |
|---|---|---|
| V1 | Repeat the two-target polling command | Both IDs appeared initially, followed by repeated batches of `empty=20`. |
| V2 | Turn the radio field off for 50 ms, turn it back on, wait 30 ms, then poll | The reader continued to detect both single tags and pairs. |

Both versions used `InListPassiveTarget` with `MaxTg=2` and Type A tags. Cycling the field stopped the repeated empty readings in this run. The log alone could not tell me whether either tag had gone to sleep.

## Four actions in one continuous run

The reader reported batches of 20 scans. I counted only complete batches with unchanged placement and counted overlapping portions of screenshots once.

| Action | Batches | Result |
|---|---:|---|
| Place A | 5 | One tag in all 100 scans |
| Leave A in place and add B | 4 | Both tags in all 80 scans, with `PAIR STABLE` |
| Remove B | 2 | `PAIR HOLD` followed by `PAIR EXIT`, then one tag in all 40 scans |
| Remove A | 2 | Empty tray in all 40 scans |

These are the four consecutive batches with both tags present. The first column gives milliseconds since startup. I removed the log prefixes and tag IDs.

```text
67354   20 scans: empty=0 single=0 dual=20 errors=0
75754   20 scans: empty=0 single=0 dual=20 errors=0
84154   20 scans: empty=0 single=0 dual=20 errors=0
92554   20 scans: empty=0 single=0 dual=20 errors=0
```

## When should the album open?

The reader must see two distinct IDs together in two consecutive scans. Their order can change. Two separate single-tag readings never count as a pair.

One missed scan pauses navigation. If the same pair returns within the next two scans, navigation resumes. Three consecutive misses close the album. A different complete pair ends the previous session immediately and starts a new confirmation sequence.

I kept the single reader for the prototype. **All 80 dual-tag scans came from one placement.** Testing repeated placements, swapping sides, and adding the printed tray and key rings would help establish how much variation the reader can tolerate.

## Reproduce the bench test

Use ESP-IDF 5.5.6 and the [wiring from the single-tag test](../03-tag.md). Run `idf.py build` inside this note’s [firmware directory](firmware/). The standalone application reads tags without writing to them. Flashing it replaces the application on the board. Check the partition layout and keep a recovery copy before using a board that already stores an album.

Open a serial monitor at 115200 baud and follow the four actions above. After each change, discard the first mixed batch and wait for at least two complete batches. For the 80-scan comparison, wait for four complete batches with both tags in place. The monitor prints tag IDs, so redact them before sharing logs.

- [Polling and radio field control](firmware/main/main.c)
- [Parsing and pair detection](firmware/main/dual.h)
- [Startup tests with simulated responses](firmware/main/selftest.h)

[Next · When should the frame show a photo?](../06-hub.md)
