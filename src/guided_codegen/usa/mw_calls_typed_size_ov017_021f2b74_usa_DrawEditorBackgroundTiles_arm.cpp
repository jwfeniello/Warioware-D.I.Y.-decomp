/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorBackgroundTiles ov017_021f2b74_usa_DrawEditorBackgroundTiles
#define GetTiledPixelAddress_0200811c target_0200811c
#define FillBufferRange target_01ff8398
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2bcc;
void FillBufferRange(u8 *, int);
u8 *GetTiledPixelAddress_0200811c(u8 *, int, int, int);
}

template <class A0, class A1, class A2, class A3>
inline u8 *backgroundTile(const A0 &image, const A1 &x, const A2 &y, A3 width) {
  return GetTiledPixelAddress_0200811c(image, x, y, width);
}

extern "C" void DrawEditorBackgroundTiles(u8 *scene) {
  u8 *save = *(u8 **)(target_021cad24 + 0xb2c);
  u8 *obj = save + 0xb104 + target_021a2bcc * 136;
  int left = 64 + *(signed char *)(obj + 133);
  int top = 32 + *(signed char *)(obj + 134);
  u8 *dst = *(u8 **)(scene + 0x1d8c4);
  FillBufferRange(scene + 0x1d8c0, 0);
  for (int ty = 0; ty < 8; ty++)
    for (int tx = 0; tx < 8; tx++) {
      int py;
      int baseY = top + ty * 8;
      int px;
      int y;
      for (py = 0; py < 8; py++) {
        y = py + baseY;
        if (y < -1) {
          dst += 8;
          continue;
        }
        if (y > 128) {
          dst += (8 - py) * 8;
          break;
        }
        for (px = 0; px < 8; px++) {
          int x = px + (left + tx * 8);
          if (x < -1) {
            dst++;
            continue;
          }
          if (x > 192) {
            dst += 8 - px;
            break;
          }
          if (x <= -1 || x >= 192 || y <= -1 || y >= 128) {
            if ((left + px) & 1) {
              *dst++ = 192;
            } else {
              *dst++ = 192;
            }
          } else if ((left + px) & 1) {
            *dst++ = *GetTiledPixelAddress_0200811c(save + 256, x, y, 24) & 240;
          } else {
            *dst++ = (*backgroundTile(save + 256, x, y, 24) & 15) << 4;
          }
        }
      }
    }
}