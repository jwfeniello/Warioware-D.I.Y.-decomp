/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyNameWithAlternateSuffix target_02031a70
#define GetTiledPixelAddress_0200811c target_0200811c
#define GetObjectAnimationByte target_02030fec
#define MemCopy32 target_020955c4
#define AppendAnimationFrame target_0202eed8
#define GetObjectAnimationByte16 target_02031458
#define CreateObjectAnimation target_0202ed94
#define IsObjectAnimationNameTaken target_020318e8
#define GetAnimationSlotByte15 target_0202e5f0
#define SetAnimationSlotByte target_0202e5d4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
int GetObjectAnimationByte16(u8 *, int, int);
int CreateObjectAnimation(u8 *, int, int);
void CopyNameWithAlternateSuffix(u8 *, u8 *, u8 *, int);
int IsObjectAnimationNameTaken(u8 *, u8 *, int, int);
int GetObjectAnimationByte(u8 *, int);
int GetAnimationSlotByte15(u8 *, int);
void SetAnimationSlotByte(u8 *, int, int);
// Block copy; the comparator treats r3 as read (conditional ldm), so the
// value retail leaves there is passed too.
void MemCopy32(u8 *, u8 *, unsigned int, int);
int AppendAnimationFrame(u8 *, int, int);
u8 *GetTiledPixelAddress_0200811c(u8 *, int, int, int);
}

// Slots: 15 groups of 0x88 bytes at 0xb104; each group holds 4 entries of
// 0x1c bytes at +0x1b (tile count at +0x16, tile indices at +0x17..).
// Tiles: 128-byte 4bpp cells at 0x3104.
extern "C" int main_0202f5e8_usa_Function(u8 *s, int a, int b, int c, int d,
                                         u8 flag, int dx, int dy) {
  if (a < 0 || a >= 15)
    return 0;
  if (b < 0 || b >= 15)
    return 0;
  if (c < 0 || c >= 4)
    return 0;
  if (d < 0 || d >= 4)
    return 0;
  if (!GetObjectAnimationByte16(s, a, c))
    return 0;
  if (!CreateObjectAnimation(s, b, d))
    return 0;
  int ga = a * 0x88, gb = b * 0x88;
  int ec = c * 0x1c, ed = d * 0x1c;
  u8 *dst = s + 0xb11f + gb + ed;
  u8 *src = s + 0xb11f + ga + ec;
  if (a == b)
    CopyNameWithAlternateSuffix(s, src, dst, flag);
  else
    CopyNameWithAlternateSuffix(s, src, dst, 0);
  if (flag) {
    for (int i = 0; i < 4; i++) {
      if (IsObjectAnimationNameTaken(s, s + 0xb11f + gb + ed, b, d))
        CopyNameWithAlternateSuffix(s, s + 0xb11f + gb + ed, dst, 1);
    }
  }
  int ka = GetObjectAnimationByte(s, a);
  int kb = GetObjectAnimationByte(s, b);
  SetAnimationSlotByte(s + 0xb104 + gb, d, GetAnimationSlotByte15(s + 0xb104 + ga, c));
  u8 *tiles = s + 0x3104;
  u8 *sa = s + ga + ec + 0xb000;
  u8 *sb = s + gb + ed + 0xb000;
  if (ka == kb) {
    int n = s[0xb104 + ga] + 1;
    MemCopy32(tiles + sa[0x11b] * 128, tiles + sb[0x11b] * 128,
                    (u16)(n * n) << 7, sb[0x11b]);
    for (int i = 1; i < sa[0x11a]; i++) {
      if (!AppendAnimationFrame(s, b, d))
        return 0;
      n = s[0xb104 + ga] + 1;
      MemCopy32(tiles + sa[0x11b + i] * 128, tiles + sb[0x11b + i] * 128,
                      (u16)(n * n) << 7, (int)(s + ga + ec + i));
    }
  } else {
    for (int i = 0; i < sa[0x11a]; i++) {
      if (i != 0 && !AppendAnimationFrame(s, b, d))
        return 0;
      int srcSize = (s[0xb104 + ga] + 1) * 16;
      int dstSize = (s[0xb104 + gb] + 1) * 16;
      u8 *srcTile = tiles + sa[0x11b + i] * 128;
      u8 *dstTile = tiles + sb[0x11b + i] * 128;
      int srcStride = srcSize / 8;
      int dstStride = dstSize / 8;
      for (int y = 0; y < dstSize; y++) {
        int sy = y + dy;
        if (sy < 0)
          continue;
        if (sy >= srcSize)
          break;
        for (int x = 0; x < dstSize; x++) {
          int sx = x + dx;
          if (sx < 0)
            continue;
          if (sx >= srcSize)
            break;
          int pix;
          if (sx & 1)
            pix = (u8)(*GetTiledPixelAddress_0200811c(srcTile, sx, sy, srcStride) >> 4);
          else
            pix = *GetTiledPixelAddress_0200811c(srcTile, sx, sy, srcStride) & 0xf;
          u8 *p = GetTiledPixelAddress_0200811c(dstTile, x, y, dstStride);
          if (x & 1)
            *p = (*p & 0xf) | (pix << 4);
          else
            *p = (*p & 0xf0) | pix;
        }
      }
    }
  }
  return 1;
}
