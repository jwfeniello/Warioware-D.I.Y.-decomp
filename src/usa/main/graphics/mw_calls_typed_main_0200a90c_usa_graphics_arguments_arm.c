/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSpriteImageMatrix main_0200a90c_usa_graphics_arguments
#define _s32_div_f target_020b3f68
#define FX_SinCosTable_ target_020ba9c0
#define MTX_ScaleApply22 target_0208f680
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned int u32;

extern int _s32_div_f();
/* Sine and cosine pairs (fx16), 4096 entries for a full turn. */
extern short FX_SinCosTable_[];
extern void MTX_ScaleApply22();

#define SIN(angle) FX_SinCosTable_[2 * ((int)(angle) >> 4)]
#define COS(angle) FX_SinCosTable_[2 * ((int)(angle) >> 4) + 1]

/* Builds the image's affine matrices from its rotation and scale: `matrix`
 * is the rotation scaled by (scaleX, scaleY), `inverseMatrix` the same
 * rotation scaled by their reciprocals (1.0 / scale in 20.12), with
 * scales in [-10, 10] taken as 10 so the division stays bounded. */
void UpdateSpriteImageMatrix(SpriteImage *image)
{
  int scaleX;
  int scaleY;
  int inverseX;
  int inverseY;
  u32 rotation[4];

  rotation[0] = COS(image->rotation);
  rotation[1] = SIN(image->rotation);
  rotation[2] = -SIN(image->rotation);
  rotation[3] = COS(image->rotation);
  MTX_ScaleApply22(rotation, image->matrix, image->scaleX, image->scaleY);
  scaleX = image->scaleX;
  scaleY = image->scaleY;
  if ( scaleX >= -SPRITE_MIN_SCALE && scaleX <= SPRITE_MIN_SCALE )
    scaleX = SPRITE_MIN_SCALE;
  if ( scaleY >= -SPRITE_MIN_SCALE && scaleY <= SPRITE_MIN_SCALE )
    scaleY = SPRITE_MIN_SCALE;
  inverseX = _s32_div_f(0x1000000, scaleX);
  inverseY = _s32_div_f(0x1000000, scaleY);
  MTX_ScaleApply22(rotation, image->inverseMatrix, inverseX, inverseY);
}
