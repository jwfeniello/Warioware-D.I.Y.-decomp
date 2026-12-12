/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BlitTiled4bppToCanvas itcm_01ff8cd0_usa_cache_types
#define GetTiledPixelAddress_0200811c target_0200811c
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
extern s32 GetTiledPixelAddress_0200811c();
extern void SetCanvasPixel();

void BlitTiled4bppToCanvas(undefined *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
  int arg2_00;
  byte *pbVar1;
  uint arg1_00;
  for (arg2_00 = 0; arg2_00 < (arg5 * 8); arg2_00 = arg2_00 + 1)
  {
    for (arg1_00 = 0; ((int) arg1_00) < (arg4 * 8); arg1_00 = arg1_00 + 1)
    {
      if (!((arg1_00 & 1) == 0))
      {
        pbVar1 = (byte *) GetTiledPixelAddress_0200811c(arg3, arg1_00, arg2_00, arg4);
        SetCanvasPixel(arg0, arg1 + arg1_00, arg2 + arg2_00, ((unsigned int)(*pbVar1)) >> 4);
      }
      else
      {
        pbVar1 = (byte *) GetTiledPixelAddress_0200811c(arg3, arg1_00, arg2_00, arg4);
        SetCanvasPixel(arg0, arg1 + arg1_00, arg2 + arg2_00, (*pbVar1) & 0xf);
      }
    }

  }

  return;
}
