/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneGlobals main_02028050_usa_InitializeSceneRuntime
#define gCompanyDoor target_021a2b5c
#define gShipShowIntro target_020c0b54
#define ResetUnusedSceneGlobals target_020280f4
#define ResetShopGlobals target_02028114
#define ResetGameMakerGlobals target_02028168
#define ResetGraphicsEditorGlobals target_02028198
#define ResetGraphicsMenuGlobals target_020281ec
#define ResetMusicEditorGlobals target_0202820c
#define ResetArrangementGlobals target_02028250
#define ResetComicHomeGlobals target_0202828c
#define ResetMicrogamePlayGlobals target_020282ac
#define ResetCenterGlobals target_020282f0
#define ResetCompanyGlobals target_02028350
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
extern "C" {
extern u8 gCompanyDoor, gShipShowIntro;
void ResetUnusedSceneGlobals();
void ResetShopGlobals();
void ResetGameMakerGlobals();
void ResetGraphicsEditorGlobals();
void ResetGraphicsMenuGlobals();
void ResetMusicEditorGlobals();
void ResetArrangementGlobals();
void ResetComicHomeGlobals();
void ResetMicrogamePlayGlobals();
void ResetCenterGlobals();
void ResetCompanyGlobals();
}

/* Gives the globals the screens keep between them (SceneGlobals and
 * SceneGlobalDefaults, wwdiy/scene_globals.h) their start values: some here,
 * the rest in one function per group of screens. Runs at start-up and when the
 * boot scene starts, so also after a soft reset. */
extern "C" void InitSceneGlobals(void) {
  ResetUnusedSceneGlobals();
  *(s32 *)((u8 *)&gCompanyDoor + 0xC8) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x2C) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0xD8) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x90) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x94) = 0;
  ResetShopGlobals();
  *(s32 *)((u8 *)&gCompanyDoor + 0x160) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x134) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x144) = 0;
  *(u8 *)((u8 *)&gShipShowIntro + 0) = 1;
  ResetGameMakerGlobals();
  ResetGraphicsEditorGlobals();
  ResetGraphicsMenuGlobals();
  *(s8 *)((u8 *)&gCompanyDoor + 0x14) = 0;
  *(s8 *)((u8 *)&gCompanyDoor + 6) = 0;
  ResetMusicEditorGlobals();
  *(s32 *)((u8 *)&gCompanyDoor + 0xD4) = 0;
  *(s32 *)((u8 *)&gShipShowIntro + 0x14) = -1;
  *(s8 *)((u8 *)&gCompanyDoor + 2) = 0;
  ResetArrangementGlobals();
  ResetComicHomeGlobals();
  ResetMicrogamePlayGlobals();
  ResetCenterGlobals();
  ResetCompanyGlobals();
}