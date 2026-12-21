#include "wwdiy/menu_ui.h"
typedef unsigned short u16;
typedef signed char s8;

void ConstructDisplayObject(MenuMask *);
/* CMask's vtable. */
extern int vtable_CMask;
void SetControlVisibility(MenuMask *, int);
void ClearMaskRows(MenuMask *);

/* Constructs a mask (CMask) on the CDisplayObject base: no shape, idle,
 * radius 1, scale 4, on main screen window 0 and drawn; hidden and
 * locked, its rows cleared. */
void *ConstructMask(MenuMask *mask)
{
  u16 bits;
  ConstructDisplayObject(mask);
  mask->vtable = &vtable_CMask;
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
  ClearMaskRows(mask);
  return mask;
}
