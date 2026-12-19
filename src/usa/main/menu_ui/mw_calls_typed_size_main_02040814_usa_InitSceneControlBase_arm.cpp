/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCaseBase main_02040814_usa_InitSceneControlBase
#define ConstructImageBuffer target_01ff81c4
#define ConstructTilemap target_02008c18
#define vtable_CCase target_020c209c
#define gNoCallback target_020bfc00
#define ConstructDisplayContainer target_0200fe84
#define ConstructPalette target_02007930
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
extern u8 vtable_CCase[];          /* the vtable of CCase */
extern SceneCallback gNoCallback;
void ConstructDisplayContainer(void *list), ConstructPalette(PaletteBuffer *),
    ConstructImageBuffer(CanvasSurface *), ConstructTilemap(BgLayer *);
}

/* Constructor of a case (CCase); InitSceneControl (0x020406dc) has the same
 * code (probably the complete- and base-object constructors). Builds the
 * base list, the palette, the four images and the two tilemaps, and
 * clears the rest: no clip window, the clip rectangle the whole screen
 * (0-255, 0-192), kind 0, no sprites, no callback. */
extern "C" CreationCase *ConstructCaseBase(CreationCase *box) {
  ConstructDisplayContainer(box);
  box->list.vtable = vtable_CCase;
  ConstructPalette(&box->palette);
  ConstructImageBuffer(&box->titleImage);
  ConstructImageBuffer(&box->image110);
  ConstructImageBuffer(&box->image138);
  ConstructImageBuffer(&box->chartBackground);
  ConstructTilemap(&box->tilemap);
  ConstructTilemap(&box->tilemap19C);
  box->layer = 0;
  box->clipWindow = CASE_CLIP_NONE;
  box->clipLeft = 0;
  box->clipRight = 255;
  box->clipTop = 0;
  box->clipBottom = 192;
  box->loaded = 0;
  box->unknown1C5 = 0;
  box->view = 0;
  box->kind = 0;
  box->dateSource = 2;
  box->color = 0;
  box->accentColor = 0;
  box->design = 0;
  box->sticker = 0;
  box->caseTitle = 0;
  box->caseAuthor = 0;
  box->sprite228 = 0;
  box->caseBrand = 0;
  box->caseOriginLabel = 0;
  for (int i = 0; i < 15; i++)
    box->sprites234[i] = 0;
  for (int i = 0; i < 6; i++)
    box->caseDateDigits[i] = 0;
  for (int i = 0; i < 3; i++)
    box->lengthDigits[i] = 0;
  for (int i = 0; i < CASE_BACK_SPRITES; i++)
    box->caseBackDateDigits[i] = 0;
  box->backSprite2AC = 0;
  box->receiver = 0;
  box->onScroll = gNoCallback;
  return box;
}
