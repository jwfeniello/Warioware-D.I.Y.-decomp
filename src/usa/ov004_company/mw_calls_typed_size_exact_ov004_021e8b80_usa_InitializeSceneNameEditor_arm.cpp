/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenBrandKeyboard ov004_021e8b80_usa_InitializeSceneNameEditor
#define SetControlVisibility target_0200ea20
#define LoadKeyboard target_0203ac8c
#define str_Menu_Factory_ov004 target_021f10b0
#define str_FactB_NCLR_ov004 target_021f10c0
#define str_FactBB_NCGR_P_ov004 target_021f10cc
#define str_FactBrd_NSCR_ov004 target_021f10dc
#define gNoCallback target_020bfc00
#define PickRandomMessageFromBank55 target_0203a7c8
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define SetWidgetListVisibility target_020116a4
#define MIi_CpuClearFast target_02095568
#define ShowKeyboardRandomButton target_0203cd4c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetKeyboardPage target_0203b2b8
#define ResetKeyboardResult target_0203b330
#define SetKeyboardText target_0203b350
#define StartDisplayFade target_02012198
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 str_Menu_Factory_ov004[];   /* "Menu/Factory" */
extern u8 str_FactB_NCLR_ov004[];   /* "FactB.NCLR" */
extern u8 str_FactBB_NCGR_P_ov004[];   /* "FactBB.NCGR.P" */
extern u8 str_FactBrd_NSCR_ov004[];   /* "FactBrd.NSCR", the brand screen's background */
extern SceneCallback gCompanyCallbacks[];
extern SceneCallback gNoCallback;
void PickRandomMessageFromBank55(), SetRomDirectory(u8 *),
    LoadPaletteFileForTarget(PaletteBuffer *, int, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), SetWidgetListVisibility(SceneList *, int),
    MIi_CpuClearFast(int, u8 *, int), LoadKeyboard(Keyboard *, int, int, int, int),
    ShowKeyboardRandomButton(Keyboard *, int), SetSpriteAnimationIndex(u8 *, int),
    SetControlVisibility(void *, int), SetKeyboardPage(Keyboard *, int),
    ResetKeyboardResult(Keyboard *), SetKeyboardText(Keyboard *, u8 *),
    StartDisplayFade(SceneFade *, int, int, int, int);
}

/* The scene seen as its control (SceneBase.control at 0x38): the
 * keyboard's callbacks run on it. The static_cast (with its null test)
 * is the retail shape. */
struct Primary {
  char bytes[56];
};
struct Secondary {
  int tag;
};
struct Scene : Primary, Secondary {};

#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)
/* The keyboard's layout (LoadKeyboard): its first BG
 * character and position. */
#define KEYBOARD_FIRST_TILE 880
#define CANCEL_HIDDEN_ANIMATION 2

/* Opens the brand keyboard after notice 4 (COMPANY_CALLBACK_OPEN_BRAND_KEYBOARD):
 * the brand screen's background from Menu/Factory on main BG0, the class
 * room's list hidden except classSprites[0]-[2], an empty brand, the
 * keyboard without cancel (a blank brand is not accepted) whose OK runs
 * COMPANY_CALLBACK_BRAND_TYPED and whose random button picks from message
 * bank 55; then a fade in. */
extern "C" void OpenBrandKeyboard(CompanyScene *s) {
  SetRomDirectory(str_Menu_Factory_ov004);
  LoadPaletteFileForTarget(gPalettes, TARGET_MAIN_BG, str_FactB_NCLR_ov004, 0);
  LoadCharacterGraphicsFile(TARGET_MAIN_BG, str_FactBB_NCGR_P_ov004, 0, 1);
  LoadScreenTilemap(gBgLayers, str_FactBrd_NSCR_ov004, 0, 0);
  SetWidgetListVisibility(&s->lists[COMPANY_GROUP_CLASS], 0);
  SetControlVisibility(&s->classSprites[0], 1);
  SetControlVisibility(&s->classSprites[1], 1);
  SetControlVisibility(&s->classSprites[2], 1);
  MIi_CpuClearFast(0, s->brand, COMPANY_BRAND_SIZE);
  s->keyboard.list.receiver = (u8 *)static_cast<Secondary *>((Scene *)s);
  LoadKeyboard(&s->keyboard, KEYBOARD_FIRST_TILE, 9, 104, 52);
  s->keyboard.allowBlank = 0;
  ShowKeyboardRandomButton(&s->keyboard, 1);
  SetSpriteAnimationIndex(s->keyboard.cancelButton.image,
                          s->keyboard.cancelAnimation = CANCEL_HIDDEN_ANIMATION);
  SetControlVisibility(&s->keyboard, 0);
  SetKeyboardPage(&s->keyboard, 0);
  SetControlVisibility(&s->keyboard.cancelButton, 0);
  SceneCallback confirm = gCompanyCallbacks[COMPANY_CALLBACK_BRAND_TYPED];
  confirm.adjust -= SCENE_CALLBACK_ADJUST;
  s->keyboard.onConfirm = confirm;
  SetControlVisibility(&s->keyboard, 1);
  ResetKeyboardResult(&s->keyboard);
  SetKeyboardText(&s->keyboard, s->brand);
  s->keyboard.randomText = (void (*)(unsigned char *))PickRandomMessageFromBank55;
  StartDisplayFade(&s->fade, SCENE_FADE_IN, COMPANY_FADE_FRAMES, 1, 1);
  s->fade.done = gNoCallback;
}
