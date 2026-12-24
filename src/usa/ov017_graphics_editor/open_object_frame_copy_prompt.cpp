#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov017_graphics_editor.h"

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
extern CB gObjectMenuCallbacks[], gNoCallback;
extern GraphicsAppState gSaveManagerHigh;
extern u8 gObjectMenuDirectory[]; /* resources of the prompt screen */
extern u8 gBgLayers[], target_021a0b0c[]; /* BG layer records */
extern u8 gMessageBank[];
extern int gGraphicsMenuObject; /* object chosen on the object screen (the copy destination) */
extern int gGraphicsSelectorObject; /* object of the animation selector (the copy source) */
void RenderResizedFramePreview(GraphicsObjectMenu *, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int), SetRomDirectory(u8 *),
    LoadScreenTilemap(u8 *, u8 *, int, int), InitTextStringBuffer(Text *),
    SetMessageArg(Text *, int, u8 *),
    SetLargePromptLayoutText(GraphicsObjectMenu *, u8 *, GraphicsImageC *, int),
    FreeTextStringBuffer(Text *),
    ShowPromptChoice2(GraphicsObjectMenu *, int, CB, CB, CB, CB, CB);
/* GetObjectName returns the object's name (and terminates it);
 * GetObjectArtName the name of one of its animations. */
u8 *GetObjectName(u8 *, int);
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
  animateCapacity = gObjectMenuCallbacks[CALLBACK_ANIMATE_CAPACITY];
  animateCapacity.encodedThisAdjustment -= 112;
  drawCapacity = gObjectMenuCallbacks[CALLBACK_DRAW_CAPACITY];
  drawCapacity.encodedThisAdjustment -= 112;
  back = gObjectMenuCallbacks[CALLBACK_BACK_TO_COPY];
  back.encodedThisAdjustment -= 112;
  copy = gObjectMenuCallbacks[CALLBACK_COPY];
  copy.encodedThisAdjustment -= 112;
  ShowPromptChoice2(menu, 0, copy, back, drawCapacity, animateCapacity, gNoCallback);
  FreeTextStringBuffer(&text);
}
