[Memory Hub](README.md) · Development log 02 of 08 · December 7, 2026

# Can six colors preserve a familiar face?

The first detail I noticed in the portrait was a scatter of colored dots across the cheeks. I sent the same photo to the panel repeatedly, checking the eyes, lips, strands of hair, and light fabric each time.

| Setting | What I saw on the panel | Decision |
|---|---|---|
| Color matching in CIELAB (Lab) | I could distinguish the edges around the eyes and hair more easily. The lip color was clearer. | Enable Lab matching |
| Floyd–Steinberg error diffusion | At first I preferred 90% because the tonal pattern at 100% looked busy. With Lab enabled, I preferred the full-strength version. | Use 100% and keep 90% for comparison |

Color matching picks one of six inks for each pixel. Error diffusion passes the remaining color difference to neighboring pixels. Together, the dots suggest gradual changes in light and shade. Up close, the grain is still visible.

## What the comparison can show

I made this choice by looking at the physical display. The reference photos for Lab on and off differ in lighting and camera distance, and I did not record the diffusion strength for every shot. Those photos cannot establish a numerical reduction in noise or serve as a controlled 90% versus 100% comparison.

[paperlesspaper’s epdoptimize](https://github.com/paperlesspaper/epdoptimize) informed my decision to evaluate color matching and dithering separately.

[Next · Does the reader recognize a returning charm?](03-tag.md)
