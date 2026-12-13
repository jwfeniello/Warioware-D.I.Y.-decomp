/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseBrandKeyboard ov004_021e9fa8_usa_SetUpMenuTransitionDisplay
#define LoadTwoResources target_0200136c
#define ReleaseKeyboardSprites target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetUpClassRoomKinds target_021e27e0
#define ShowControlWithParams target_02012198
#define GetSpriteShapeSizeIndex target_02007eb0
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
extern u8 target_021f0db8[];   /* "Menu/Company" */
extern u8 target_021f0e5c[];   /* "CompanyBTutB.NCLR" */
extern u8 target_021f0e84[];   /* "CompanyBTutB.NCGR.P" */
void LoadTwoResources(u8 *), ReleaseKeyboardSprites(Keyboard *),
    LoadSceneResourceDefault(PaletteBuffer *, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadTileResourceAt(BgLayer *, int, CompanyTilemap *), SetWidgetListVisibility(SceneList *, int),
    SetControlVisibility(CompanySprite *, int), SetUpClassRoomKinds(CompanyScene *, int),
    ShowControlWithParams(SceneFade *, int, int, int, int);
int GetSpriteShapeSizeIndex(int);
}

#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)

/* After the brand is typed (COMPANY_CALLBACK_BRAND_DONE): releases the
 * keyboard, puts the class room's graphics back on main BG0 and its list
 * (with classSprites[3] hidden), sets up the lesson kinds and fades in;
 * then COMPANY_CALLBACK_BRAND_MESSAGE (ResetMenuStorageMessage) runs. */
extern "C" void CloseBrandKeyboard(CompanyScene *s) {
  LoadTwoResources(target_021f0db8);
  ReleaseKeyboardSprites(&s->keyboard);
  LoadSceneResourceDefault(&gPalettes[GetSpriteShapeSizeIndex(TARGET_MAIN_BG)], target_021f0e5c,
                  0);
  LoadCharacterGraphicsFile(TARGET_MAIN_BG, target_021f0e84, 0, 1);
  LoadTileResourceAt(gBgLayers, 0, &s->classTilemaps[1]);
  SetWidgetListVisibility(&s->lists[COMPANY_GROUP_CLASS], 1);
  SetControlVisibility(&s->classSprites[3], 0);
  SetUpClassRoomKinds(s, gCompanyLessonKind);
  ShowControlWithParams(&s->fade, SCENE_FADE_IN, COMPANY_FADE_FRAMES, 1, 1);
  FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_BRAND_MESSAGE);
}
