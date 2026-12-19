/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPrepareWork main_0204aebc_usa_PrepareScriptSceneData
#define gSaveManager target_021a2d24
#define SetGameObjectOrder target_020315fc
#define ClearAllWinConditions target_0203075c
#define ClearObjectRule target_02030520
#define DeleteObjectArt target_02030328
#define LoadWholeCreation target_0202be60
#define FreeSavedCreationCopy target_0202b2c0
#define InitGameSongPatterns target_020304f0
#define ClearGameRules target_0202e7e4
#define ClearObjectAnimationEntry target_0203039c
#define AppendAnimationFrame target_0202eed8
#define ClearGameBackground target_020302c0
#define ClearAllObjectRules target_0203064c
#define gSaveWriteRecord target_021cb850
#define KeepSavedCreationCopy target_0202b26c
#define IsCreationHeaderValid target_0202da58
#define StartGameBackground target_0202ea58
#define RemoveRuleActionChecked target_020306b0
#define RemoveObjectAnimationFrame target_02030404
#define ResetAllMicrogameObjects target_02030688
#define ClearAllGameObjects target_020302ec
#define ReadScriptU8 target_0204c6d4
#define gScriptCommand target_021cc998
#define gTutorialScript target_021cc990
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern u8 target_021b5d24[], gSaveManager[], target_021c3d24[],
    target_021a2d5f[], target_021b5d6c[];
extern int target_021cb860[];
extern u8 *gSaveWriteRecord;
void LoadWholeCreation(u8 *, u8 *, int, int, int), FreeSavedCreationCopy(u8 *),
    KeepSavedCreationCopy(u8 *, u8 *, int);
int IsCreationHeaderValid(u8 *);
void ClearGameBackground(u8 *);
void StartGameBackground(u8 *);
void ClearObjectAnimationEntry(u8 *, int, int);
void AppendAnimationFrame(u8 *, int, int);
void InitGameSongPatterns(u8 *);
void ClearObjectRule(u8 *, int, int);
void ClearAllWinConditions(u8 *);
void RemoveRuleActionChecked(u8 *, int, int, int);
void RemoveObjectAnimationFrame(u8 *, int, int, int);
void ResetAllMicrogameObjects(u8 *);
void ClearAllObjectRules(u8 *, int);
void ClearAllGameObjects(u8 *);
void ClearGameRules(u8 *);
void DeleteObjectArt(u8 *, int);
void SetGameObjectOrder(u8 *, int, int);
}

extern "C" int ScriptCmdPrepareWork(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 slot = 0, value = 0;
  ReadScriptU8(script, &slot, command + 4);
  ReadScriptU8(script, &value, command + 12);
  if (!script[0xd5]) {
    script[0xd5] = 1;
    u8 *const buffer = target_021b5d24;
    target_021cb860[slot] = value;
    LoadWholeCreation(gSaveManager, buffer, slot, 3, value);
    if (!IsCreationHeaderValid(buffer)) {
      LoadWholeCreation(gSaveManager, buffer, slot, 4, value);
    }
    FreeSavedCreationCopy(gSaveManager);
    KeepSavedCreationCopy(gSaveManager, buffer, slot);
    switch (*(int *)(gTutorialScript + 0xd0)) {
    case 0:
      break;
    case 1: {
      ClearGameBackground(buffer);
      StartGameBackground(buffer);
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
      ClearAllWinConditions(buffer);
      break;
    }
    case 5: {
      RemoveRuleActionChecked(buffer, 0, 1, 2);
      ClearAllWinConditions(buffer);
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
      ClearAllWinConditions(buffer);
      break;
    }
    case 11: {
      ClearObjectRule(buffer, 0, 2);
      ClearAllObjectRules(buffer, 1);
      ClearAllWinConditions(buffer);
      break;
    }
    case 12: {
      ClearObjectRule(buffer, 0, 2);
      ClearObjectRule(buffer, 1, 1);
      ClearAllWinConditions(buffer);
      break;
    }
    case 13: {
      ClearObjectRule(buffer, 1, 1);
      break;
    }
    case 15: {
      *(signed char *)(gSaveManager + 0x1a) = -1;
      ClearGameBackground(buffer);
      target_021c3d24[0x605] = 0;
      ClearAllGameObjects(buffer);
      InitGameSongPatterns(buffer);
      ClearGameRules(buffer);
      break;
    }
    case 16: {
      DeleteObjectArt(buffer, 0);
      DeleteObjectArt(buffer, 1);
      DeleteObjectArt(buffer, 2);
      ClearGameRules(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 17: {
      InitGameSongPatterns(buffer);
      DeleteObjectArt(buffer, 2);
      ClearGameRules(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 18: {
      DeleteObjectArt(buffer, 2);
      ClearGameRules(buffer);
      target_021c3d24[0x605] = 1;
      break;
    }
    case 19: {
      DeleteObjectArt(buffer, 2);
      ClearObjectRule(buffer, 0, 1);
      ClearAllObjectRules(buffer, 2);
      ClearAllWinConditions(buffer);
      SetGameObjectOrder(buffer, 0, 1);
      SetGameObjectOrder(buffer, 1, 0);
      break;
    }
    case 20: {
      ClearAllWinConditions(buffer);
      SetGameObjectOrder(buffer, 0, 2);
      SetGameObjectOrder(buffer, 1, 1);
      SetGameObjectOrder(buffer, 2, 0);
      break;
    }
    case 21: {
      SetGameObjectOrder(buffer, 0, 2);
      SetGameObjectOrder(buffer, 1, 1);
      SetGameObjectOrder(buffer, 2, 0);
      break;
    }
    case 22: {
      FreeSavedCreationCopy(gSaveManager);
      LoadWholeCreation(gSaveManager, buffer, slot, 4, value);
      break;
    }
    case 23: {
      FreeSavedCreationCopy(gSaveManager);
      LoadWholeCreation(gSaveManager, buffer, slot, 4, value);
      break;
    }
    case 67: {
      FreeSavedCreationCopy(gSaveManager);
      LoadWholeCreation(gSaveManager, buffer, 0, 7, 0);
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
