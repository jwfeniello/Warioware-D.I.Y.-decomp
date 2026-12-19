/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenNameKeyboard ov002_021ecce8_usa_InitializeSceneNameEditor
#define SetControlVisibility target_0200ea20
#define gPalettes target_021a0a6c
#define PickRandomMessageFromBank54 target_0203a708
#define gBgLayers target_021a0ad0
#define str_Menu_Factory_ov002 target_021f268c
#define str_FactB_NCLR_ov002 target_021f269c
#define str_FactBB_NCGR_P_ov002 target_021f26a8
#define str_FactNam_NSCR_ov002 target_021f26b8
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define HideShopControls target_021e751c
#define MIi_CpuClearFast target_02095568
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetKeyboardPage target_0203b2b8
#define ResetKeyboardResult target_0203b330
#define SetKeyboardText target_0203b350
#define StartDisplayFade target_02012198
#define SetWidgetListVisibility target_020116a4
#define gNoCallback target_020bfc00
/* NAMES END */
#include "generated/prompt_positions.h"
extern "C" {
/* ov002 strings: "Menu/Factory", "FactB.NCLR", "FactBB.NCGR", "FactNam.NSCR"
 * (the name screen's graphics are the factory's). */
extern u8 gPalettes[], gBgLayers[], str_Menu_Factory_ov002[],
    str_FactB_NCLR_ov002[], str_FactBB_NCGR_P_ov002[], str_FactNam_NSCR_ov002[];
/* gShopSteps (wwdiy/shop.h, which this file does not include: its
 * declarations of gPalettes and SceneCallback differ from these). */
extern MemberCallbackRecord target_021ef7c0[];
void PickRandomMessageFromBank54(), SetRomDirectory(u8 *),
    LoadPaletteFileForTarget(u8 *, int, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadScreenTilemap(u8 *, u8 *, int, int), HideShopControls(u8 *),
    SetWidgetListVisibility(u8 *, int), MIi_CpuClearFast(int, u8 *, int),
    LoadKeyboard(u8 *, int, int, int, int), ShowKeyboardRandomButton(u8 *, int),
    SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    SetKeyboardPage(u8 *, int), ResetKeyboardResult(u8 *),
    SetKeyboardText(u8 *, u8 *), StartDisplayFade(u8 *, int, int, int, int);
}

/* The scene as its two bases: the scene control (SceneBase.control at
 * 0x38) is the second base, so static_cast gives the receiver. */
struct Primary {
  char bytes[56];
};
struct Secondary {
  int tag;
};
struct Scene : Primary, Secondary {};
typedef void (Scene::*SceneCallback)();
typedef void (Secondary::*BaseCallback)();

/* The shop's keyboard and its fields, as byte offsets from the scene (the
 * retail code addresses them so; see ShopScene and Keyboard). */
#define KEYBOARD (s + 0x225E4)                      /* ShopScene.keyboard */
#define KEYBOARD_RECEIVER (s + 0x225E4 + 0x58)      /* keyboard.list.receiver */
#define ALLOW_BLANK (s[0x225E4 + 0xB626])           /* keyboard.allowBlank */
#define CANCEL_BUTTON (s + 0x225E4 + 0xADA0)        /* keyboard.cancelButton */
#define CANCEL_IMAGE (s + 0x225E4 + 0xADA0 + 0xC8)  /* keyboard.cancelButton.image */
#define CANCEL_ANIMATION (s + 0x225E4 + 0xB62A)     /* keyboard.cancelAnimation */
#define ON_CONFIRM (s + 0x225E4 + 0xB630)           /* keyboard.onConfirm */
#define RANDOM_TEXT (s + 0x225E4 + 0xB648)          /* keyboard.randomText */
#define EDITED_NAME (s + 0x2DC30)                   /* ShopScene.editedName */
#define FADE (s + 0x2208C)                          /* ShopScene.fade */
#define FADE_DONE (s + 0x2208C + 0xB4)              /* ShopScene.fade.done */

/* Step 117 (gShopSteps): opens the name keyboard. Loads the name screen's
 * graphics (Menu/Factory FactB.NCLR, FactBB.NCGR, FactNam.NSCR on BG
 * layer 0), clears editedName, attaches the keyboard to the scene control,
 * lays it out (880, 9, 104, 52), refuses a blank name, shows the random
 * button, sets the cancel button's animation to 2 and hides it, sets the
 * keyboard's confirm callback to WriteEditedTextAndShowControl_Ov002
 * (step 147) and its random names to PickRandomMessageFromBank54, opens it
 * on editedName and fades the screen in. */
extern "C" void OpenNameKeyboard(u8 *s) {
  SetRomDirectory(str_Menu_Factory_ov002);
  LoadPaletteFileForTarget(gPalettes, 20, str_FactB_NCLR_ov002, 0);
  LoadCharacterGraphicsFile(20, str_FactBB_NCGR_P_ov002, 0, 1);
  LoadScreenTilemap(gBgLayers, str_FactNam_NSCR_ov002, 0, 0);
  HideShopControls(s);
  MIi_CpuClearFast(0, EDITED_NAME, 19);
  *(u8 **)KEYBOARD_RECEIVER = (u8 *)static_cast<Secondary *>((Scene *)s);
  LoadKeyboard(KEYBOARD, 880, 9, 104, 52);
  ALLOW_BLANK = 0;
  ShowKeyboardRandomButton(KEYBOARD, 1);
  SetSpriteAnimationIndex(CANCEL_IMAGE, *(short *)CANCEL_ANIMATION = 2);
  SetControlVisibility(KEYBOARD, 0);
  SetKeyboardPage(KEYBOARD, 0);
  SetControlVisibility(CANCEL_BUTTON, 0);
  MemberCallbackRecord cb = target_021ef7c0[147]; /* SHOP_STEP_NAME_CONFIRMED */
  cb.encodedThisAdjustment -= 112;                 /* SCENE_CALLBACK_ADJUST */
  *(MemberCallbackRecord *)ON_CONFIRM = cb;
  SetControlVisibility(KEYBOARD, 1);
  ResetKeyboardResult(KEYBOARD);
  SetKeyboardText(KEYBOARD, EDITED_NAME);
  *(void (**)())RANDOM_TEXT = PickRandomMessageFromBank54;
  StartDisplayFade(FADE, 1, 16, 1, 1);
  *(MemberCallbackRecord *)FADE_DONE = gNoCallback;
}
