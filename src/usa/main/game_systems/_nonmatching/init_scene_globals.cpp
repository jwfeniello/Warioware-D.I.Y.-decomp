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
 * boot scene starts, so also after a soft reset.
 *
 * One pair of instructions comes out swapped (jobEditorTab's store). With the
 * variables defined one by one in this file instead of declared as one block,
 * the compiler gives exactly the retail code: they were separate variables
 * of this source file. Their order in memory depends on their names, which
 * are not known, so the block stays declared. */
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
