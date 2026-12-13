/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMaskRoundedRect main_0204656c_usa_loadtypes
#define SetTextRowWindows target_02046700_a5
#define FX_Sqrt target_0208f6f8_a1
#define ClearTextRowBuffer target_0204645c_a1
#define SetMaskRowPair target_0204674c_a5
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

typedef unsigned int uint;
typedef unsigned short ushort;
extern s32 SetTextRowWindows(MenuMask *, s32, s32, s32, u16);
extern s32 FX_Sqrt(s32);
extern void ClearTextRowBuffer(MenuMask *);
extern void SetMaskRowPair(MenuMask *, s32, s32, s32, u16);

/* Draws a rounded rectangle into the mask's rows: centre (x, y), half
 * sizes, corners of `radius` (a plain rectangle, SetTextRowWindows, for
 * radius 0). Each row d from the centre, up and down, gets half width
 * halfWidth, narrowed in the last `radius` rows to
 * halfWidth - radius + sqrt(radius^2 - (d - (halfHeight - radius))^2). */
void DrawMaskRoundedRect(MenuMask *mask,int x,int y,ushort halfWidth,ushort halfHeight,ushort radius)

{
  uint r;
  int root;
  int row;
  int cornerStart;
  ushort rowHalfWidth;
  
  if (0 == radius) {
    SetTextRowWindows(mask,x,y,(uint)halfWidth,halfHeight);
  }
  else {
    ClearTextRowBuffer(mask);
    r = (uint)radius;
    row = 0;
    cornerStart = halfHeight - r;
    while ((int)(uint)halfHeight > row) {
      rowHalfWidth = halfWidth;
      if (row > cornerStart) {
        root = row - cornerStart;
        /* 20.12 square root, rounded towards zero to an integer. */
        root = FX_Sqrt((r * r - root * root) * 0x1000);
        rowHalfWidth = (halfWidth - radius) + ((int)(root + ((uint)(root >> 0xb) >> 0x14)) >> 0xc);
      }
      SetMaskRowPair(mask,row,x,y,rowHalfWidth);
      row = row + 1;
    }
  }
  return;
}
