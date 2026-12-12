/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PopulateObjectAnimationSelector ov017_021fd148_usa_PopulateObjectAnimationSelector
#define gGraphicsSelectorObject target_021a2ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define gGraphicsMenuAnimation target_021a2ba0
#define FlushCopyGraphicsTiles target_020086d8
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define gGraphicsMenuObject target_021a2c64
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gBgLayers target_021a0ad0
#define gNoCallback target_020bfc00
#define GetObjectSize target_02030fec
#define GetObjectArtFrameCount target_02031458
#define GetSpriteTileNumber target_0200aa84
#define GetObjectFrameTiles_02031498 target_02031498
#define IsObjectAnimationEditLocked target_021ff7f0
#define GetObjectArtName target_02031018
#define GetMessageString target_0200c3cc
#define ConstructImageBuffer target_01ff81c4
#define InitFramePreviewCanvas target_02035d60
#define SetEntryAnimation target_02011960
#define WritePackedTileRegion target_01ff8bc4
#define FillCanvas target_01ff8398
#define DrawSpriteText_020376c4 target_020376c4
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define RefreshObjectAnimationSelector_021fe400 target_021fe400
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsSelectorObject;  /* object shown in the animation selector */
extern int gGraphicsMenuAnimation;  /* animation chosen on the object screen */
extern int gGraphicsMenuObject;  /* object chosen on the object screen */
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
extern u8 target_02206ca4[], gBgLayers[], target_02206dac[], target_021a0b0c[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
/* The size of an object and the frame count of animation (object, animation). */
int GetObjectSize(u8 *, int), GetObjectArtFrameCount(u8 *, int, int);
int GetSpriteTileNumber(u8 *), GetObjectFrameTiles_02031498(u8 *, int, int, int);
/* Returns 1 when animation (object, animation) may not be edited; the first
 * argument is not used. */
int IsObjectAnimationEditLocked(void *, int, int);
/* Returns the name of animation (object, animation). */
u8 *GetObjectArtName(u8 *, int, int);
u8 *GetMessageString(u8 *, int);
void ConstructImageBuffer(GraphicsSurface *), InitFramePreviewCanvas(GraphicsSurface *, int),
    SetSpriteAnimationIndex(u8 *, short), SetEntryAnimation(GraphicsWidget *, int, int),
    WritePackedTileRegion(GraphicsSurface *, int), FillCanvas(GraphicsSurface *, int),
    FlushCopyGraphicsTiles(int, u8 *, int, int), DrawSpriteText_020376c4(GraphicsWidget *, u8 *, int),
    SetControlVisibility(GraphicsWidget *, int), MoveControlToControl(GraphicsWidget *, GraphicsWidget *),
    LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int), FillTilemapRange(u8 *, int),
    RefreshObjectAnimationSelector_021fe400(GraphicsObjectMenu *),
    MoveSpriteToObjectPos(GraphicsWidget *, GraphicsWidget *, int, int), DestructImageBuffer(GraphicsSurface *);
}

/* Entries of the callback table. */
#define CALLBACK_SELECT_ANIMATION 24     /* SelectObjectFrameSlot */
#define CALLBACK_SELECT_NEW_ANIMATION 52 /* SelectObjectFrameSlot */
#define MESSAGE_NO_ANIMATION 36          /* shown as the name of an empty animation */
#define VRAM_OBJ_TILES 24                /* FlushCopyGraphicsTiles target of the icons */
/* Icons of animationWidgets[ANIMATION_ICONS + i]. */
#define ICON_ANIMATION 0xa5              /* + animation */
#define ICON_LOCKED 0x56                 /* + object size */
#define ICON_NEW 0x64                    /* + object size */
#define ICON_BUTTON 0x52                 /* + object size, on the animation buttons */

/* Fills the animation selector with the four animations of `object`
 * (stored in 021a2ba4) and chooses `selected` (-1: the first animation
 * with frames, which also becomes 021a2ba0 when that is -1). Per
 * animation: the frame tiles show how many frames it has; an animation
 * with frames gets its icon drawn from frame 0 and SelectObjectFrameSlot
 * as the button's press handler; an empty one gets the new icon with the
 * same handler, or, when locked, the locked icon and no handler; the name
 * label shows its name or message 36. Then places the mark and the cursor
 * on the chosen animation, loads the selector's screen and refreshes it. */
extern "C" void PopulateObjectAnimationSelector(GraphicsObjectMenu *menu, int object, int selected) {
  u8 **activeRecord = &gSaveManagerHigh.game;
  gGraphicsSelectorObject = object;
  menu->animation = selected;
  int size = GetObjectSize((*activeRecord), gGraphicsSelectorObject);
  GraphicsSurface image;
  ConstructImageBuffer(&image);
  InitFramePreviewCanvas(&image, size);
  int i = 0;
  do {
    int count = GetObjectArtFrameCount((*activeRecord), gGraphicsSelectorObject, i);
    GraphicsWidget *widgets = menu->animationWidgets;
    GraphicsWidget *icon = &widgets[ANIMATION_ICONS + i];
    GraphicsWidget *button = &widgets[ANIMATION_BUTTONS + i];
    GraphicsWidget *frames = &widgets[ANIMATION_FRAME_TILES + 4 * i];
    if (count) {
      if (menu->animation == -1)
        menu->animation = i;
      if (gGraphicsMenuAnimation == -1)
        gGraphicsMenuAnimation = i;
    }
    SetSpriteAnimationIndex(button->image, (short)(size + ICON_BUTTON));
    {
      int j = 0;
      do {
        SetEntryAnimation(&frames[j], 0, j < count ? 0 : 8);
      } while (++j < 4);
    }
    if (count) {
      SetSpriteAnimationIndex(icon->image, (short)(i + ICON_ANIMATION));
      MemberCallbackRecord cb = target_02205524[CALLBACK_SELECT_ANIMATION];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)&button->pressCallback = cb;
      unsigned short tile = GetSpriteTileNumber(icon->image);
      /* `count` is known to be nonzero here; the retail code tests it again. */
      if (count)
        WritePackedTileRegion(&image, GetObjectFrameTiles_02031498((*activeRecord), gGraphicsSelectorObject, i, 0));
      else
        FillCanvas(&image, 0);
      FlushCopyGraphicsTiles(VRAM_OBJ_TILES, image.pixels, tile * 128, image.size);
    } else if (IsObjectAnimationEditLocked(menu, gGraphicsMenuObject, i)) {
      SetSpriteAnimationIndex(icon->image, (short)(size + ICON_LOCKED));
      *(MemberCallbackRecord *)&button->pressCallback = gNoCallback;
    } else {
      SetSpriteAnimationIndex(icon->image, (short)(size + ICON_NEW));
      MemberCallbackRecord cb = target_02205524[CALLBACK_SELECT_NEW_ANIMATION];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)&button->pressCallback = cb;
    }
    {
      int j = 0;
      do {
        frames[j].imagePalette = 0;
      } while (++j < 4);
    }
    button->imagePalette = 0;
    icon->imagePalette = 0;
    u8 *name = count ? GetObjectArtName((*activeRecord), gGraphicsSelectorObject, i)
                     : GetMessageString(gMessageBank, MESSAGE_NO_ANIMATION);
    DrawSpriteText_020376c4(&menu->animationWidgets[ANIMATION_NAMES + i], name, 1);
  } while (++i < 4);
  SetControlVisibility(&menu->animationWidgets[ANIMATION_MARK], menu->animation != -1);
  SetControlVisibility(&menu->animationWidgets[ANIMATION_CURSOR], menu->animation != -1);
  if (menu->animation != -1) {
    GraphicsWidget *button = &menu->animationWidgets[ANIMATION_BUTTONS + menu->animation];
    MoveControlToControl(&menu->animationWidgets[ANIMATION_MARK], button);
    MoveControlToControl(&menu->animationWidgets[ANIMATION_CURSOR], button);
  }
  LoadTwoResources(target_02206ca4);
  LoadScreenTilemap(gBgLayers, target_02206dac, 0, 0);
  FillTilemapRange(target_021a0b0c, 0);
  RefreshObjectAnimationSelector_021fe400(menu);
  GraphicsWidget *active = &menu->animationWidgets[ANIMATION_BUTTONS + menu->animation];
  MoveSpriteToObjectPos(&menu->animationWidgets[ANIMATION_MARK], active, 8, 4);
  MoveSpriteToObjectPos(&menu->animationWidgets[ANIMATION_CURSOR], active, 8, 4);
  DestructImageBuffer(&image);
}
