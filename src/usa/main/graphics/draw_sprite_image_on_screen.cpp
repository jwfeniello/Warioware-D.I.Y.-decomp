#include "wwdiy/widget.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned int u32;

extern "C" {
const void *GetSpriteImageCell(SpriteImage *);
void MTX_ScaleApply22(const int *from, int *to, int scaleX, int scaleY);
int _s32_div_f(int, int);
int NNS_G2dEntryOamManagerAffine(OamManager *, int *);
int NNS_G2dMakeCellToOams(SpriteOam *, int, const void *, int *, const int *, int, int);
void NNS_G2dEntryOamManExOam(OamManagerEx *, SpriteOam *, int priority);
/* Sine and cosine pairs (fx16), 4096 for a full turn. */
extern const short FX_SinCosTable_[];
}

/* SpriteImage.attributes and attributes0 as the bit fields the entries
 * get added to them, as in BuildSpriteOamEntries. */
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

#define SIN(angle) FX_SinCosTable_[2 * ((int)(angle) >> 4)]
#define COS(angle) FX_SinCosTable_[2 * ((int)(angle) >> 4) + 1]
/* The image's own rotation and scales with those of the animation. */
#define ANGLE (image->animationRotation + image->rotation)
#define SCALE_X Multiply(image->animationScaleX, image->scaleX)
#define SCALE_Y Multiply(image->animationScaleY, image->scaleY)

struct Position {
  int x, y;
};

#pragma always_inline on
static inline int Multiply(int a, int b) { return a * b / SPRITE_SCALE_ONE; }
/* SCREEN_MAIN or SCREEN_SUB. */
static inline int ScreenOf(u32 target) { return target & GRAPHICS_MAIN_ENGINE ? SCREEN_MAIN : SCREEN_SUB; }
static inline int EntryY(const SpriteOam *entry) { return (s8)entry->y; }

static inline void AdjustEntry(SpriteImage *image, SpriteOam *entry) {
  entry->tile += ADJUST_2.tile;
  entry->priority += ADJUST_2.priority;
  entry->palette += ADJUST_2.palette;
  entry->size += ADJUST_0.size;
  entry->mode += ADJUST_0.mode;
}
static inline void PlaceEntry(SpriteOam *entry, u8 y) {
  entry->affineBits = 0;
  entry->y = y;
}

/* Draws a sprite image on the engine in `target`, `yOffset` pixels lower:
 * turns the cell it shows into OAM entries and enters them in the engine's
 * extended OAM manager, last entry first, with the image's priority. The
 * offset, rotation and scale of the animation's current frame are added to
 * the image's own; if they are not neutral, `matrix` and `inverseMatrix` are
 * built with them (as UpdateSpriteImageMatrix does). An affine image goes
 * through the matrix and is left out as a whole when it is off the screen.
 * Otherwise the cell is made at (x, 0), each entry's y is worked out here and
 * those off the screen are left out. Hidden images (negative cell or
 * sequence) draw nothing. */
extern "C" void DrawSpriteImageOnScreen(SpriteImage *image, u32 target, int yOffset) {
  if (image->animations && image->sequence < 0)
    return;
  if (!image->animations && image->cell < 0)
    return;
  OamManager *manager = &gOamSystem.managers[ScreenOf(target)];
  OamManagerEx *managerEx = &gOamManagers[ScreenOf(target)];
  const void *cell = GetSpriteImageCell(image);
  int animated = 0;
  Position position;
  SpriteOam entries[SPRITE_MAX_OAM];
  if (image->animations) {
    position.x = (image->animationX << 12) + image->x;
    position.y = (image->animationY << 12) + image->y + (yOffset << 12);
    if (image->animationRotation != 0 || image->animationScaleX != SPRITE_SCALE_ONE ||
        image->animationScaleY != SPRITE_SCALE_ONE) {
      animated = 1;
      int rotation[4];
      rotation[0] = COS(ANGLE);
      rotation[1] = SIN(ANGLE);
      rotation[2] = -SIN(ANGLE);
      rotation[3] = COS(ANGLE);
      MTX_ScaleApply22(rotation, image->matrix, SCALE_X, SCALE_Y);
      int scaleX = SCALE_X;
      int scaleY = SCALE_Y;
      if (scaleX >= -SPRITE_MIN_SCALE && scaleX <= SPRITE_MIN_SCALE)
        scaleX = SPRITE_MIN_SCALE;
      if (scaleY >= -SPRITE_MIN_SCALE && scaleY <= SPRITE_MIN_SCALE)
        scaleY = SPRITE_MIN_SCALE;
      int inverseX = _s32_div_f(SPRITE_SCALE_ONE * SPRITE_SCALE_ONE, scaleX);
      int inverseY = _s32_div_f(SPRITE_SCALE_ONE * SPRITE_SCALE_ONE, scaleY);
      MTX_ScaleApply22(rotation, image->inverseMatrix, inverseX, inverseY);
    }
  } else {
    position.x = image->x;
    position.y = image->y + (yOffset << 12);
  }

  if (image->affine || animated) {
    if (!(position.x > SPRITE_MIN_X && position.x < SPRITE_MAX_X))
      return;
    if (!(position.y > SPRITE_MIN_Y && position.y < SPRITE_MAX_Y))
      return;
    int i;
    int affineIndex = NNS_G2dEntryOamManagerAffine(manager, image->inverseMatrix);
    int count = NNS_G2dMakeCellToOams(entries, SPRITE_MAX_OAM, cell, image->matrix, &position.x,
                                      affineIndex, image->doubleSize);
    for (i = count - 1; i >= 0; i--) {
      AdjustEntry(image, &entries[i]);
      NNS_G2dEntryOamManExOam(managerEx, &entries[i], image->priority);
    }
    gOamEntryCounts[ScreenOf(target)] += count;
  } else {
    if (!(position.x > SPRITE_MIN_X && position.x < SPRITE_MAX_X))
      return;
    int left[2];
    left[0] = position.x;
    left[1] = 0;
    int count = NNS_G2dMakeCellToOams(entries, SPRITE_MAX_OAM, cell, 0, left, 0, 0);
    for (int i = count - 1; i >= 0; i--) {
      int y = EntryY(&entries[i]) + (position.y >> 12);
      if (y > SPRITE_ENTRY_MIN_Y && y < SPRITE_ENTRY_MAX_Y) {
        AdjustEntry(image, &entries[i]);
        PlaceEntry(&entries[i], y);
        NNS_G2dEntryOamManExOam(managerEx, &entries[i], image->priority);
      }
    }
    gOamEntryCounts[ScreenOf(target)] += count;
  }
}
