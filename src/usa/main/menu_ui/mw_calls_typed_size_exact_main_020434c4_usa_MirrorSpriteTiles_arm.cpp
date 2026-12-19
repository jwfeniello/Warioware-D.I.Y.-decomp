/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MirrorSpriteTiles main_020434c4_usa_MirrorSpriteTiles
#define MIi_CpuCopyFast target_020955c4
#define MIi_CpuClearFast target_02095568
/* NAMES END */

typedef unsigned char u8;
extern "C" void MIi_CpuCopyFast(const u8 *, u8 *, unsigned);
extern "C" void MIi_CpuClearFast(int, u8 *, unsigned);
/* One tile row of the tutorial balloon at `width` tiles for the right
 * speaker, the mirror image of CopyTileRowsAndClearPadding
 * (FillScenePanelCanvasRows): the balloon's right end tile (src +
 * sourceRight) goes mirrored to dest + leftOffset and its left end tile
 * (src + sourceLeft) mirrored to dest + rightOffset (4bpp: bytes reversed
 * in a row, nibbles swapped); when wider than 3 tiles the tile after the
 * left end goes to dest + middleOffset unchanged. Then the tiles of the
 * 8-tile block before leftOffset are cleared. */
extern "C" void MirrorSpriteTiles(u8 *dest, const u8 *src, int leftOffset, int rightOffset, int middleOffset, int sourceLeft, int sourceRight, u8 width)
{
  const u8 *readLeft;
  const u8 *readRight;
  u8 *right;
  u8 *left;
  const u8 *srcByte;
  int pos[2]; /* pos[0] = row, pos[1] = column */
  if (width > 3)
  {
    MIi_CpuCopyFast((src + sourceLeft) + 32, dest + middleOffset, 32);
  }
  pos[0] = 0;
  readLeft = src + sourceLeft;
  readRight = (src + sourceRight) + 3;
  right = (dest + rightOffset) + 3;
  left = dest;
  left += leftOffset;
  for (; pos[0] < 8; pos[0]++)
  {
    for (pos[1] = 0; pos[1] < 8; pos[1] += 2)
    {
      *left = 0;
      *right = 0;
      srcByte = readLeft++;
      u8 b = *(readRight--);
      *(left++) = ((b & 15) << 4) | ((b & 240) >> 4);
      b = *srcByte;
      *(right--) = ((b & 15) << 4) | ((b & 240) >> 4);
    }

    readRight += 8;
    right += 8;
  }

  int tail = width % 8;
  if (tail > 0)
  {
    int tiles = 8 - tail;
    MIi_CpuClearFast(0, (dest + leftOffset) - (tiles * 32), tiles * 32);
  }
}
