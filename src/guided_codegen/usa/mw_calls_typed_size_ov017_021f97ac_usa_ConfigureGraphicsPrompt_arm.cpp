/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressDeleteAnimationButton ov017_021f97ac_usa_ConfigureGraphicsPrompt
#define gNoCallback target_020bfc00
#define ObjectRulesUseArt target_02030b3c
#define gGraphicsSelectorObject target_021a2ba4
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
#define ShowSelectionPromptMessage target_02038ab8
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_02038514 target_02038514
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsSelectorObject; /* object of the animation selector */
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void PlaySoundEffect(GraphicsSound *, int);
int ObjectRulesUseArt(u8 *, int, int);
int GetMessageString(u8 *, int);
void ShowSelectionPromptMessage(GraphicsObjectMenu *, int, GraphicsImageC *, int),
    ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    SizePromptToText(GraphicsObjectMenu *, GraphicsImageC *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(GraphicsObjectMenu *, u8 *, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord);
}

/* Entries of the callback table. */
#define CALLBACK_DELETE_ANIMATION 72 /* AnimateObjectCapacityRefund */
#define CALLBACK_REFRESH_PREVIEW 73  /* RefreshObjectFramePreview */
#define CALLBACK_PLAY_SOUND 74       /* PlaySoundEffect24 */
#define PROMPT_CONFIRM_DELETE 0x100004
#define PROMPT_IN_USE 0x100005
#define SOUND_REFUSE 3

/* Press handler (table entry 50), probably the delete animation button.
 * When ObjectRulesUseArt is nonzero for the chosen animation
 * (probably: the microgame's rules use it), refuses with sound 3 and
 * prompt 0x100005. Otherwise presses the button and asks with prompt
 * 0x100004; its actions run PlaySoundEffect24, RefreshObjectFramePreview
 * and AnimateObjectCapacityRefund, which counts the tiles back and clears
 * the animation (ClearObjectAnimationEntry). */
extern "C" void PressDeleteAnimationButton(GraphicsObjectMenu *menu,
                                                           GraphicsWidget *button) {
  int inUse =
      ObjectRulesUseArt(gSaveManagerHigh.game,
                      gGraphicsSelectorObject, menu->animation);
  if (inUse != 0) {
    PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
    int promptText = GetMessageString(gMessageBank, PROMPT_IN_USE);
    SizePromptToText(menu, &menu->tilemaps[2], promptText, 512, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(menu, gNoCallback, gNoCallback);
  } else {
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    ShowSelectionPromptMessage(menu, PROMPT_CONFIRM_DELETE, &menu->tilemaps[2], 512);
    MemberCallbackRecord callback0, callback1, callback2;
    callback2 = target_02205524[CALLBACK_DELETE_ANIMATION];
    callback2.encodedThisAdjustment -= 112;
    callback1 = target_02205524[CALLBACK_REFRESH_PREVIEW];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_02205524[CALLBACK_PLAY_SOUND];
    callback0.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(menu, 0, callback0, gNoCallback, callback1, callback2,
                    gNoCallback);
  }
}
