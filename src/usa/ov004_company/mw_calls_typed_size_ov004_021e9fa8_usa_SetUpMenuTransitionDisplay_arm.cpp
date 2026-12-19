/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseBrandKeyboard ov004_021e9fa8_usa_SetUpMenuTransitionDisplay
#define str_Menu_Company target_021f0db8
#define str_CompanyBTutB_NCLR target_021f0e5c
#define str_CompanyBTutB_NCGR_P target_021f0e84
#define SetRomDirectory target_0200136c
#define ReleaseKeyboardSprites target_0203b2e8
#define LoadPaletteFile target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define CopyWholeTilemap target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetUpClassRoomKinds target_021e27e0
#define StartDisplayFade target_02012198
#define GetPaletteIndexForTarget target_02007eb0
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
/* The scene's member functions run on its control (SceneBase.control at
 * 0x38). The callback table holds them as members of the scene; a
 * static_cast to a member of the control base lowers the adjustment by
 * SCENE_CALLBACK_ADJUST, as a stored copy needs. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
#define FADE_DONE(s) (*(Callback *)&(s)->fade.done)
#define CALLBACK(index) static_cast<Callback>(gCompanyCallbacks[index])
extern "C" {
extern Action gCompanyCallbacks[];
extern u8 gCompanyLessonKind;
extern u8 str_Menu_Company[];   /* "Menu/Company" */
extern u8 str_CompanyBTutB_NCLR[];   /* "CompanyBTutB.NCLR" */
extern u8 str_CompanyBTutB_NCGR_P[];   /* "CompanyBTutB.NCGR.P" */
void SetRomDirectory(u8 *), ReleaseKeyboardSprites(Keyboard *),
    LoadPaletteFile(PaletteBuffer *, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    CopyWholeTilemap(BgLayer *, int, CompanyTilemap *), SetWidgetListVisibility(SceneList *, int),
    SetControlVisibility(CompanySprite *, int), SetUpClassRoomKinds(CompanyScene *, int),
    StartDisplayFade(SceneFade *, int, int, int, int);
int GetPaletteIndexForTarget(int);
}

#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)

/* After the brand is typed (COMPANY_CALLBACK_BRAND_DONE): releases the
 * keyboard, puts the class room's graphics back on main BG0 and its list
 * (with classSprites[3] hidden), sets up the lesson kinds and fades in;
 * then COMPANY_CALLBACK_BRAND_MESSAGE (ResetMenuStorageMessage) runs. */
extern "C" void CloseBrandKeyboard(CompanyScene *s) {
  SetRomDirectory(str_Menu_Company);
  ReleaseKeyboardSprites(&s->keyboard);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(TARGET_MAIN_BG)], str_CompanyBTutB_NCLR,
                  0);
  LoadCharacterGraphicsFile(TARGET_MAIN_BG, str_CompanyBTutB_NCGR_P, 0, 1);
  CopyWholeTilemap(gBgLayers, 0, &s->classTilemaps[1]);
  SetWidgetListVisibility(&s->lists[COMPANY_GROUP_CLASS], 1);
  SetControlVisibility(&s->classSprites[3], 0);
  SetUpClassRoomKinds(s, gCompanyLessonKind);
  StartDisplayFade(&s->fade, SCENE_FADE_IN, COMPANY_FADE_FRAMES, 1, 1);
  FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_BRAND_MESSAGE);
}
