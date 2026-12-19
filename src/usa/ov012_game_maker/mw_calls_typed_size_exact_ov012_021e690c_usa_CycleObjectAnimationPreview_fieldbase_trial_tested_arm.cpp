/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CycleObjectAnimationPreview ov012_021e690c_usa_CycleObjectAnimationPreview_v0
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define GetObjectFrameTiles_02031498 target_02031498
#define GetObjectArtFrameCount target_02031458
#define GetSpriteTileNumber target_0200aa84
#define WritePackedTileRegion target_01ff8bc4
#define UploadSpriteTilesToVram target_020087c8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
/* RTTI descriptors: the control's class and the sprite class it is cast
 * to. */
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
extern int gMakerObject;
u8 *__dynamic_cast(u8 *object, u8 *fromType, u8 *toType, int);
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int animation, int frame);
int GetObjectArtFrameCount(u8 *game, int object, int animation), GetSpriteTileNumber(u8 *image);
void WritePackedTileRegion(CanvasSurface *canvas, u8 *tiles),
    UploadSpriteTilesToVram(int target, u8 *pixels, int offset, int size, int),
    SetSpriteAnimationIndex(u8 *image, short animation);
}

/* The image of a sprite, added after the sprite's address: `->image`
 * folds 0xC8 into the array's base and the code differs. */
#define IMAGE_OF(sprite) ((u8 *)(sprite) + 0xC8)

/* Callback of an animation preview of the object shown (the preview's id
 * is the animation): when the control is a sprite and the animation has
 * frames, shows its next frame (wrapping around), uploads the frame's
 * picture to the preview's sprite tiles on the sub screen and marks the
 * frames: used, missing, and the one shown. */
extern "C" void CycleObjectAnimationPreview(MicrogameMaker *scene, MakerWidget *preview) {
  MakerWidget *control = preview;
  if (control)
    control = (MakerWidget *)__dynamic_cast((u8 *)control, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  if (!control)
    return;
  u8 **game = (u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET);
  int count = GetObjectArtFrameCount(*game, gMakerObject, preview->id);
  if (!count)
    return;
  if (count == 1)
    scene->previewFrame[preview->id] = 0;
  else {
    int *frames = scene->previewFrame;
    frames[preview->id]++;
    int animation = preview->id;
    while (frames[animation] > count - 1)
      frames[animation] -= count;
    while (frames[animation] < 0)
      frames[animation] += count;
  }
  int animation = preview->id;
  int frame = scene->previewFrame[animation];
  WritePackedTileRegion(&scene->animationFrames[animation],
                        GetObjectFrameTiles_02031498(*game, gMakerObject, animation, frame));
  int offset = ((unsigned short)GetSpriteTileNumber(IMAGE_OF(&scene->animationPreviews[preview->id]))) << 7;
  CanvasSurface *picture = &scene->animationFrames[preview->id];
  UploadSpriteTilesToVram(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, picture->pixels, offset, picture->size, 0);
  for (int i = 0; i < MAKER_FRAMES; i++) {
    SetSpriteAnimationIndex(IMAGE_OF(&scene->frameMarks[preview->id][i]),
                            i < count ? i + FRAME_MARK_USED : i + FRAME_MARK_EMPTY);
  }
  SetSpriteAnimationIndex(IMAGE_OF(&scene->frameMarks[preview->id][frame]), frame + FRAME_MARK_SHOWN);
}
