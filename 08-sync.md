[Memory Hub](README.md) · Development log 08 of 08 · December 13, 2026

# How do photos reach the table?

When someone saves a photo, their phone prepares an image for the six-color screen. The computer sends the frame only the display images from the shared album. The frame combines the two charm IDs in a consistent order, so either friend can place their charm first.

## Keeping the last complete album

The frame has two storage areas. It writes incoming photos to the spare area, checks each image against its expected hash, and checks the album list again before switching over. If a transfer stops halfway through, the previous complete album remains available.

That choice has a privacy trade-off. An offline frame can retain older content. Deleting a photo or replacing a charm requires a separate check that the frame has received the change.

With test data, I checked the album list, the 20-photo limit, the size and hash of each display image, and the rejection of requests for images from other albums.

## Why did the board keep restarting?

The last line I could see mentioned display initialization. Reading a full boot cycle showed that the album cache was already ready. Wi-Fi had allocated only 8 of its 10 receive buffers. Initialization returned `ESP_ERR_NO_MEM`, and the board restarted.

**V2.1 · Display memory.** The display routine held an extra 172,800-byte copy of the image until the panel finished refreshing. I replaced it with a 4,096-byte buffer that sends the image in chunks and releases the memory after the final transfer. I also kept offline browsing available if Wi-Fi initialization failed.

On the next run, Wi-Fi allocated all 10 buffers and began receiving four photos. The serial connection dropped after the second save. A later boot log confirmed that all four photos were in the cache.

**V2.2 · Reader startup.** A failed first I²C write could end the reader task. I moved reader initialization ahead of the display and Wi-Fi. If communication failed, the album stayed locked and the reader retried.

**V2.3 · Hardware check.** The clock line repeatedly read low even before the display and Wi-Fi started. Reading resumed after I replaced the clock wire and cycled power. Since I changed both at once, I could not isolate the cause.

## Eight checks on the assembled prototype

After reconnecting power to the button module, I ran these checks in order. All eight passed in this session.

| Step | Action | Observed behavior |
|---:|---|---|
| 1 | Leave the tray empty | The standby prompt stayed visible. |
| 2 | Place one charm | The prompt stayed visible. |
| 3 | Add the matching charm | The shared album opened. |
| 4 | Press green | The next photo appeared. |
| 5 | Press red | The previous photo returned. |
| 6 | Remove one charm | The frame returned to standby. |
| 7 | Upload a new photo from a phone | The frame synced automatically. |
| 8 | Place both charms again | The new photo appeared on the E Ink screen. |

I recorded these results by operating the prototype. The serial log captured `album: OPEN` and `PAIR STABLE` before Miniterm reported an access error. I could not determine why the monitor disconnected.

## Could I leave the computer behind?

I disconnected USB power from the computer and started the frame on a power bank. Both charms opened the cached album, the buttons turned pages, and removing one charm returned the frame to standby. Syncing new photos still requires the computer’s local network service. I did not measure battery life.

[Back to the development log](README.md)
