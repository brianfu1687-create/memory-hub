[Memory Hub](README.md) · Development log 07 of 08 · December 13, 2026

# Who controls a shared photo?

Each friend scans a personal QR code on the computer before meeting. On their phone, they choose a friend, tap **Save**, and select the photos they want to share. Both friends can browse the shared album. Only the person who added a photo can adjust its crop or remove it. An **Undo** option lets them reverse an accidental upload.

## What leaves the phone?

The browser creates a copy with a maximum long edge of 1,200 pixels for later cropping, a 2:3 preview, and a six-color image oriented for the mounted display. The original stays on the phone. The computer stores a separate album for each pair of friends, with up to 20 photos per album.

## Testing the boundaries

I used two browser sessions to upload test images and a third to request an image outside its album.

| Attempt | Result |
|---|---|
| Add an image from each of the two sessions | Both friends could see both previews. |
| Delete the other person’s photo | The server rejected the request. |
| Read a photo from an unrelated album | The server denied access. |
| Add a 21st photo | The server kept the album at 20. |

This round used browser sessions and test images. I could register previously tested charms from saved readings. For a new charm, I simulated the serial input. At this point, testing with two physical phones, binding real charms, and syncing to the display were still separate tasks.

[Next · How do photos reach the table?](08-sync.md)
