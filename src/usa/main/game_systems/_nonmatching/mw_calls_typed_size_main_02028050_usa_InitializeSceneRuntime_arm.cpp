/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSceneRuntime main_02028050_usa_InitializeSceneRuntime
#define gCompanyDoor target_021a2b5c
#define gShipShowIntro target_020c0b54
#define ResetSceneRuntimeTimers target_020280f4
#define ResetSceneRuntimeGlobalsA target_02028114
#define ResetSceneRuntimeGlobals target_02028168
#define ResetSceneRuntimeGlobalsB target_02028198
#define ResetSceneRuntimeCounters target_020281ec
#define ResetSceneRuntimeStateA target_0202820c
#define ResetSceneRuntimeState target_02028250
#define ResetSceneRuntimeStateFlags target_0202828c
#define ResetSceneRuntimeStateB target_020282ac
#define ResetSceneRuntimeFieldsA target_020282f0
#define ResetSceneRuntimeFieldsB target_02028350
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
extern "C" {
extern u8 gCompanyDoor, gShipShowIntro;
void ResetSceneRuntimeTimers();
void ResetSceneRuntimeGlobalsA();
void ResetSceneRuntimeGlobals();
void ResetSceneRuntimeGlobalsB();
void ResetSceneRuntimeCounters();
void ResetSceneRuntimeStateA();
void ResetSceneRuntimeState();
void ResetSceneRuntimeStateFlags();
void ResetSceneRuntimeStateB();
void ResetSceneRuntimeFieldsA();
void ResetSceneRuntimeFieldsB();
}

extern "C" void InitializeSceneRuntime(void) {
  ResetSceneRuntimeTimers();
  *(s32 *)((u8 *)&gCompanyDoor + 0xC8) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x2C) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0xD8) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x90) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x94) = 0;
  ResetSceneRuntimeGlobalsA();
  *(s32 *)((u8 *)&gCompanyDoor + 0x160) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x134) = 0;
  *(s32 *)((u8 *)&gCompanyDoor + 0x144) = 0;
  *(u8 *)((u8 *)&gShipShowIntro + 0) = 1;
  ResetSceneRuntimeGlobals();
  ResetSceneRuntimeGlobalsB();
  ResetSceneRuntimeCounters();
  *(s8 *)((u8 *)&gCompanyDoor + 0x14) = 0;
  *(s8 *)((u8 *)&gCompanyDoor + 6) = 0;
  ResetSceneRuntimeStateA();
  *(s32 *)((u8 *)&gCompanyDoor + 0xD4) = 0;
  *(s32 *)((u8 *)&gShipShowIntro + 0x14) = -1;
  *(s8 *)((u8 *)&gCompanyDoor + 2) = 0;
  ResetSceneRuntimeState();
  ResetSceneRuntimeStateFlags();
  ResetSceneRuntimeStateB();
  ResetSceneRuntimeFieldsA();
  ResetSceneRuntimeFieldsB();
}