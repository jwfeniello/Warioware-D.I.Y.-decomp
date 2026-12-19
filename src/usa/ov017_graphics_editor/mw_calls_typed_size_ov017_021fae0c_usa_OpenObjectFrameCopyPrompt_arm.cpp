/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenObjectFrameCopyPrompt ov017_021fae0c_usa_OpenObjectFrameCopyPrompt
#define SetMessageArg target_0200c250
#define gGraphicsSelectorObject target_021a2ba4
#define SetControlVisibility target_0200ea20
#define InitTextStringBuffer target_0200c034
#define ExpandTextMarkers target_0200c084
#define GetObjectName target_02030f94
#define GetObjectArtName target_02031018
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define gObjectMenuDirectory target_02206ca4
#define str_GTOE1_NSCR target_02206dac
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define gGraphicsMenuObject target_021a2c64
#define GetObjectSize target_02030fec
#define RenderResizedFramePreview target_021fde64
#define SetUpAnimationPlayer target_021ff4e0
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetLargePromptLayoutText target_02038b48
#define FreeTextStringBuffer target_0200c05c
#define ShowPromptChoice2 target_02038290
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

typedef MemberCallbackRecord CB;
/* A message being built: InitTextStringBuffer allocates `buffer`,
 * SetMessageArg fills the markers ExpandTextMarkers replaces. */
struct Text {
  int header;
  u8 *buffer;
  u8 rest[68];
};
extern "C" {
/* The object screen's callback table and the empty callback. */
extern CB target_02205524[], gNoCallback;
extern GraphicsAppState gSaveManagerHigh;
extern u8 gObjectMenuDirectory[], str_GTOE1_NSCR[]; /* resources of the prompt screen */
extern u8 gBgLayers[], target_021a0b0c[]; /* BG layer records */
extern u8 gMessageBank[];
extern int gGraphicsMenuObject; /* object chosen on the object screen (the copy destination) */
extern int gGraphicsSelectorObject; /* object of the animation selector (the copy source) */
u8 GetObjectSize(u8 *, int); /* object size 0-3 */
void RenderResizedFramePreview(GraphicsObjectMenu *, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int),
    SetRomDirectory(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int),
    FillTilemapRange(u8 *, int), SetControlVisibility(GraphicsWidgetList *, int),
    JumpObjectMotionToForwardEnd(GraphicsWidget *), InitTextStringBuffer(Text *),
    SetMessageArg(Text *, int, u8 *), ExpandTextMarkers(Text *, u8 *),
    SetLargePromptLayoutText(GraphicsObjectMenu *, u8 *, GraphicsImageC *, int),
    FreeTextStringBuffer(Text *),
    ShowPromptChoice2(GraphicsObjectMenu *, int, CB, CB, CB, CB, CB);
/* GetObjectName returns the object's name (and terminates it);
 * GetObjectArtName the name of one of its animations. */
u8 *GetObjectName(u8 *, int), *GetObjectArtName(u8 *, int, int),
    *GetMessageString(u8 *, int);
}

/* Entries of the callback table. */
#define CALLBACK_BACK_TO_COPY 27     /* OpenFrameCopyOrResize */
#define CALLBACK_COPY 53             /* CopyAnimationBetweenObjects */
#define CALLBACK_DRAW_CAPACITY 102   /* DrawObjectEditorCapacity */
#define CALLBACK_ANIMATE_CAPACITY 104 /* AnimateObjectEditorCapacity */
#define PROMPT_CONFIRM_COPY 0x100000 /* with the source object and animation names */

/* Asks whether to copy the chosen animation (table entries 55 and 60):
 * draws the frames at the destination object's size, loads the prompt
 * screen, hides the menu buttons, the animation list and the resize
 * panel, closes the OK button and shows prompt 0x100000 with the source
 * object's name and the animation's name. Its actions are
 * CopyAnimationBetweenObjects, OpenFrameCopyOrResize (back) and the
 * capacity drawing and animation. */
extern "C" void OpenObjectFrameCopyPrompt(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveManagerHigh.game;
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  int size = GetObjectSize(*game, gGraphicsMenuObject);
  menu->selectorObject = gGraphicsSelectorObject;
  RenderResizedFramePreview(menu, size);
  SetUpAnimationPlayer(menu, size);
  SetRomDirectory(gObjectMenuDirectory);
  LoadScreenTilemap(gBgLayers, str_GTOE1_NSCR, 0, 0);
  FillTilemapRange(target_021a0b0c, 0);
  SetControlVisibility(&menu->menuList, 0);
  SetControlVisibility(&menu->animationList, 0);
  SetControlVisibility(&menu->resizePanel, 0);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[MENU_BUTTON_OK]);
  Text text;
  InitTextStringBuffer(&text);
  SetMessageArg(&text, 2, GetObjectName(*game, gGraphicsSelectorObject));
  SetMessageArg(
      &text, 3,
      GetObjectArtName(*game, gGraphicsSelectorObject, menu->animation));
  ExpandTextMarkers(&text, GetMessageString(gMessageBank, PROMPT_CONFIRM_COPY));
  SetLargePromptLayoutText(menu, text.buffer, &menu->tilemaps[1], 512);
  CB copy, back, drawCapacity, animateCapacity;
  animateCapacity = target_02205524[CALLBACK_ANIMATE_CAPACITY];
  animateCapacity.encodedThisAdjustment -= 112;
  drawCapacity = target_02205524[CALLBACK_DRAW_CAPACITY];
  drawCapacity.encodedThisAdjustment -= 112;
  back = target_02205524[CALLBACK_BACK_TO_COPY];
  back.encodedThisAdjustment -= 112;
  copy = target_02205524[CALLBACK_COPY];
  copy.encodedThisAdjustment -= 112;
  ShowPromptChoice2(menu, 0, copy, back, drawCapacity, animateCapacity, gNoCallback);
  FreeTextStringBuffer(&text);
}
