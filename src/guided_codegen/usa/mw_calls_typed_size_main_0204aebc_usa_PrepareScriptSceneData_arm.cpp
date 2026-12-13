/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareScriptSceneData main_0204aebc_usa_PrepareScriptSceneData
#define gSaveManager target_021a2d24
#define SetObjectOrder target_020315fc
#define ResetAllMicrogameSlots target_0203075c
#define ClearObjectRule target_02030520
#define DeleteObjectArt target_02030328
#define LoadSaveRecordToBuffer target_0202be60
#define FreeSaveDataBuffer target_0202b2c0
#define InitGameSongPatterns target_020304f0
#define ClearScriptSceneData target_0202e7e4
#define ClearObjectAnimationEntry target_0203039c
#define AppendAnimationFrame target_0202eed8
#define ClearMicrogameScriptData target_020302c0
#define ClearAllObjectRules target_0203064c
#define gSaveWriteRecord target_021cb850
#define AllocAndLoadSceneBuffer target_0202b26c
#define IsValidArchiveHeader target_0202da58
#define ClearBackgroundBuffer target_0202ea58
#define RemoveRuleActionChecked target_020306b0
#define RemoveObjectAnimationFrame target_02030404
#define ResetAllMicrogameObjects target_02030688
#define ClearAllGameObjects target_020302ec
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_021b5d24[], gSaveManager[], target_021c3d24[],
    target_021a2d5f[], target_021b5d6c[];
extern int target_021cb860[];
extern u8 *gSaveWriteRecord;
void LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int), FreeSaveDataBuffer(u8 *),
    AllocAndLoadSceneBuffer(u8 *, u8 *, int);
int IsValidArchiveHeader(u8 *);
void ClearMicrogameScriptData(u8 *);
void ClearBackgroundBuffer(u8 *);
void ClearObjectAnimationEntry(u8 *, int, int);
void AppendAnimationFrame(u8 *, int, int);
void InitGameSongPatterns(u8 *);
void ClearObjectRule(u8 *, int, int);
void ResetAllMicrogameSlots(u8 *);
void RemoveRuleActionChecked(u8 *, int, int, int);
void RemoveObjectAnimationFrame(u8 *, int, int, int);
void ResetAllMicrogameObjects(u8 *);
void ClearAllObjectRules(u8 *, int);
void ClearAllGameObjects(u8 *);
void ClearScriptSceneData(u8 *);
void DeleteObjectArt(u8 *, int);
void SetObjectOrder(u8 *, int, int);
}

extern "C" int PrepareScriptSceneData(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 slot = 0, value = 0;
  ResolveScriptVariableOperandU8(script, &slot, command + 4);
  ResolveScriptVariableOperandU8(script, &value, command + 12);
  if (!script[0xd5]) {
    script[0xd5] = 1;
    u8 *const buffer = target_021b5d24;
    target_021cb860[slot] = value;
    LoadSaveRecordToBuffer(gSaveManager, buffer, slot, 3, value);
    if (!IsValidArchiveHeader(buffer)) {
      LoadSaveRecordToBuffer(gSaveManager, buffer, slot, 4, value);
    }
    FreeSaveDataBuffer(gSaveManager);
    AllocAndLoadSceneBuffer(gSaveManager, buffer, slot);
    switch (*(int *)(gTutorialScript + 0xd0)) {
    case 0:
      break;
    case 1: {
      ClearMicrogameScriptData(buffer);
      ClearBackgroundBuffer(buffer);
      break;
    }
    case 2: {
      ClearObjectAnimationEntry(buffer, 0, 0);
      AppendAnimationFrame(buffer, 0, 0);
      break;
    }
    case 3: {
      InitGameSongPatterns(buffer);
      break;
    }
    case 4: {
      ClearObjectRule(buffer, 0, 1);
      ResetAllMicrogameSlots(buffer);
      break;
    }
    case 5: {
      RemoveRuleActionChecked(buffer, 0, 1, 2);
      ResetAllMicrogameSlots(buffer);
      break;
    }
    case 7: {
      RemoveObjectAnimationFrame(buffer, 0, 0, 1);
      ClearObjectAnimationEntry(buffer, 0, 1);
      AppendAnimationFrame(buffer, 0, 1);
      break;
    }
    case 8: {
      ClearObjectAnimationEntry(buffer, 0, 1);
      AppendAnimationFrame(buffer, 0, 1);
      break;
    }
    case 9: {
      InitGameSongPatterns(buffer);
      break;
    }
    case 10: {
      ResetAllMicrogameObjects(buffer);
      ResetAllMicrogameSlots(buffer);
      break;
    }
    case 11: {
      ClearObjectRule(buffer, 0, 2);
      ClearAllObjectRules(buffer, 1);
      ResetAllMicrogameSlots(buffer);
      break;
    }
    case 12: {
      ClearObjectRule(buffer, 0, 2);
      ClearObjectRule(buffer, 1, 1);
      ResetAllMicrogameSlots(buffer);
      break;
    }
    case 13: {
      ClearObjectRule(buffer, 1, 1);
      break;
    }
    case 15: {
      *(signed char *)(gSaveManager + 0x1a) = -1;
      ClearMicrogameScriptData(buffer);
      target_021c3d24[0x605] = 0;
      ClearAllGameObjects(buffer);
      InitGameSongPatterns(buffer);
      ClearScriptSceneData(buffer);
      break;
    }
    case 16: {
      DeleteObjectArt(buffer, 0);
      DeleteObjectArt(buffer, 1);
      DeleteObjectArt(buffer, 2);
      ClearScriptSceneData(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 17: {
      InitGameSongPatterns(buffer);
      DeleteObjectArt(buffer, 2);
      ClearScriptSceneData(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 18: {
      DeleteObjectArt(buffer, 2);
      ClearScriptSceneData(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 19: {
      DeleteObjectArt(buffer, 2);
      ClearObjectRule(buffer, 0, 1);
      ClearAllObjectRules(buffer, 2);
      ResetAllMicrogameSlots(buffer);
      SetObjectOrder(buffer, 0, 1);
      SetObjectOrder(buffer, 1, 0);
      break;
    }
    case 20: {
      ResetAllMicrogameSlots(buffer);
      SetObjectOrder(buffer, 0, 2);
      SetObjectOrder(buffer, 1, 1);
      SetObjectOrder(buffer, 2, 0);
      break;
    }
    case 21: {
      SetObjectOrder(buffer, 0, 2);
      SetObjectOrder(buffer, 1, 1);
      SetObjectOrder(buffer, 2, 0);
      break;
    }
    case 22: {
      FreeSaveDataBuffer(gSaveManager);
      LoadSaveRecordToBuffer(gSaveManager, buffer, slot, 4, value);
      break;
    }
    case 23: {
      FreeSaveDataBuffer(gSaveManager);
      LoadSaveRecordToBuffer(gSaveManager, buffer, slot, 4, value);
      break;
    }
    case 67: {
      FreeSaveDataBuffer(gSaveManager);
      LoadSaveRecordToBuffer(gSaveManager, buffer, 0, 7, 0);
      target_021b5d24[0x5a] = 0;
      u8 *src = gSaveManager + 0x3b;
      u8 *dst = target_021b5d6c;
      if (src)
        for (int i = 0; i < 19; i++)
          *dst++ = *src++;
      break;
    }
    }
  }
  u8 **const out = &gSaveWriteRecord;
  u8 *buf = target_021b5d24;
  (*out = buf)[0xa5] = 2;
  script[0xd5] = 0;
  return 0;
}
