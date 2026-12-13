/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMask main_02045d24_usa_ast
#define ConstructWidget_0200dc94 target_0200dc94
#define SetControlVisibility target_0200ea20
#define ClearTextRowBuffer target_0204645c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned short u16;
typedef signed char s8;

void ConstructWidget_0200dc94(MenuMask *);
/* CMask's vtable. */
extern int target_020c2244;
void SetControlVisibility(MenuMask *, int);
void ClearTextRowBuffer(MenuMask *);

/* Constructs a mask (CMask) on the CDisplayObject base: no shape, idle,
 * radius 1, scale 4, on main screen window 0 and drawn; hidden and
 * locked, its rows cleared. */
void *ConstructMask(MenuMask *mask)
{
  u16 bits;
  ConstructWidget_0200dc94(mask);
  mask->vtable = &target_020c2244;
  mask->mode = MASK_IDLE;
  mask->shape = MASK_SHAPE_NONE;
  mask->buffer = 0;
  mask->radius = 1;
  /* enabled, mainScreen and window0 set as byte operations in this
   * order (MaskBits). */
  bits = (mask->bits = mask->bits | 4);
  mask->bits = (s8) ((bits & (~1)) | 1);
  mask->bits = mask->bits | 2;
  mask->rowTarget = 0;
  mask->duration = 0;
  mask->scale = 4;
  SetControlVisibility(mask, 0);
  mask->flags |= SCENE_CONTROL_LOCKED;
  ClearTextRowBuffer(mask);
  return mask;
}
