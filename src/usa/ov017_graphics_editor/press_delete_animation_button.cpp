#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
int ObjectRulesUseArt(u8 *, int, int);
void ShowPromptSingleA(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord), SizePromptToText(GraphicsObjectMenu *, GraphicsImageC *, int, int, int, int, int, int), ShowPromptChoice2(GraphicsObjectMenu *, u8 *, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord);
}

/* Entries of the callback table. */
#define CALLBACK_DELETE_ANIMATION 72 /* AnimateObjectCapacityRefund */
#define CALLBACK_REFRESH_PREVIEW 73  /* RefreshObjectFramePreview */
#define CALLBACK_PLAY_SOUND 74       /* PlayAnimationDeleteSound */
#define PROMPT_CONFIRM_DELETE 0x100004
#define PROMPT_IN_USE 0x100005
#define SOUND_REFUSE 3

/* Press handler (table entry 50), probably the delete animation button.
 * When ObjectRulesUseArt is nonzero for the chosen animation
 * (probably: the microgame's rules use it), refuses with sound 3 and
 * prompt 0x100005. Otherwise presses the button and asks with prompt
 * 0x100004; its actions run PlayAnimationDeleteSound, RefreshObjectFramePreview
 * and AnimateObjectCapacityRefund, which counts the tiles back and clears
 * the animation (DeleteObjectAnimation). */
extern "C" void PressDeleteAnimationButton(GraphicsObjectMenu *menu,
                                                           GraphicsWidget *button) {
  int inUse =
      ObjectRulesUseArt(gSaveManagerHigh.game,
                      gGraphicsSelectorObject, menu->animation);
  if (inUse != 0) {
    PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
    int promptText = GetMessageString(gMessageBank, PROMPT_IN_USE);
    SizePromptToText(menu, &menu->tilemaps[2], promptText, 512, 1, 11, 12, 20);
    ShowPromptSingleA(menu, gNoCallback, gNoCallback);
  } else {
    ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
    SetLargePromptLayoutMessage(menu, PROMPT_CONFIRM_DELETE, &menu->tilemaps[2], 512);
    MemberCallbackRecord callback0, callback1, callback2;
    callback2 = gObjectMenuCallbacks[CALLBACK_DELETE_ANIMATION];
    callback2.encodedThisAdjustment -= 112;
    callback1 = gObjectMenuCallbacks[CALLBACK_REFRESH_PREVIEW];
    callback1.encodedThisAdjustment -= 112;
    callback0 = gObjectMenuCallbacks[CALLBACK_PLAY_SOUND];
    callback0.encodedThisAdjustment -= 112;
    ShowPromptChoice2(menu, 0, callback0, gNoCallback, callback1, callback2,
                    gNoCallback);
  }
}
