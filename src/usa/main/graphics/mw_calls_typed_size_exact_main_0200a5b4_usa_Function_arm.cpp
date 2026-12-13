/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildSpriteOamEntries main_0200a5b4_usa_Function
#define NNS_G2dMakeCellToOams target_02089b5c
#define GetSpriteImageCell target_02009ee8
#define NNS_G2dEntryOamManagerAffine target_02088d2c
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned int u32;

extern "C" const void *GetSpriteImageCell(SpriteImage *);
extern "C" int NNS_G2dEntryOamManagerAffine(OamManager *, int *);
extern "C" int NNS_G2dMakeCellToOams(SpriteOam *, int, const void *, int *, int *, int, int);

/* SpriteImage.attributes and attributes0 as the bit fields the entries
 * get added to them; adding through the fields compiles to the retail
 * code. */
struct AttributeAdjust {
  u16 tile : 10;
  u16 priority : 2;
  u16 palette : 4;
};
struct Attribute0Adjust {
  u16 size : 2;
  u16 mode : 2;
};
#define ADJUST_2 (*(AttributeAdjust *)&image->attributes)
#define ADJUST_0 (*(Attribute0Adjust *)&image->attributes0)

#define ADJUST(image, entry)                 \
  do {                                       \
    (entry)->tile += ADJUST_2.tile;          \
    (entry)->priority += ADJUST_2.priority;  \
    (entry)->palette += ADJUST_2.palette;    \
    (entry)->size += ADJUST_0.size;          \
    (entry)->mode += ADJUST_0.mode;          \
  } while (0)

/* Turns the image's current cell into OAM entries in `entries` (at most
 * SPRITE_MAX_OAM) and returns how many, or 0 when the image is hidden,
 * off screen or the cell does not fit. An affine image is placed at its
 * position with its inverse matrix entered as an affine parameter in the
 * OAM manager of the engine in `target`. Otherwise the cell is made at
 * (x, 0) and each entry's y is moved by the image's y afterwards; entries
 * that end up outside (-64, 192) are left unadjusted. */
extern "C" int BuildSpriteOamEntries(SpriteImage *image, u32 target, SpriteOam *entries) {
  int hasAnimation = (int)image->animations;
  if (hasAnimation != 0 && image->sequence < 0)
    return 0;
  if (hasAnimation == 0 && image->cell < 0)
    return 0;
  /* Byte offset of the engine's OAM manager in gOamSystem. */
  int offset = ((target & GRAPHICS_MAIN_ENGINE) == 0 ? SCREEN_SUB : SCREEN_MAIN) * sizeof(OamManager);
  u8 *system = (u8 *)&gOamSystem;
  const void *cell = GetSpriteImageCell(image);
  if (image->affine) {
    int x = image->x;
    if (!(x > SPRITE_MIN_X && x < SPRITE_MAX_X))
      return 0;
    int y = image->y;
    if (!(y > SPRITE_MIN_Y && y < SPRITE_MAX_Y))
      return 0;
    int affineIndex = NNS_G2dEntryOamManagerAffine((OamManager *)(system + offset), image->inverseMatrix);
    int count = NNS_G2dMakeCellToOams(entries, SPRITE_MAX_OAM, cell, image->matrix, &image->x,
                                      affineIndex, image->doubleSize);
    if (count == SPRITE_OAM_FAILED)
      return 0;
    for (int i = count - 1; i >= 0; i--) {
      SpriteOam *entry = entries + i;
      ADJUST(image, entry);
    }
    return count;
  } else {
    int x = image->x;
    if (!(x > SPRITE_MIN_X && x < SPRITE_MAX_X))
      return 0;
    int position[2];
    position[0] = *(u32 *)&image->x;
    position[1] = 0;
    int count = NNS_G2dMakeCellToOams(entries, SPRITE_MAX_OAM, cell, 0, position, 0, 0);
    if (count == SPRITE_OAM_FAILED)
      return 0;
    for (int i = count - 1; i >= 0; i--) {
      SpriteOam *entry = entries + i;
      int y = (s8)entry->y + (image->y >> 12);
      if (y > SPRITE_ENTRY_MIN_Y && y < SPRITE_ENTRY_MAX_Y) {
        ADJUST(image, entry);
        entry->y = y;
      }
    }
    return count;
  }
}
