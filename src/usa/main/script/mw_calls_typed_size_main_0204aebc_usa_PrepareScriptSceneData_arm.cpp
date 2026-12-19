/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPrepareWork main_0204aebc_usa_PrepareScriptSceneData
#define gSaveManager target_021a2d24
#define SetGameObjectOrder target_020315fc
#define ClearAllWinConditions target_0203075c
#define LoadWholeCreation target_0202be60
#define ClearObjectRule target_02030520
#define DeleteObjectArt target_02030328
#define FreeSavedCreationCopy target_0202b2c0
#define InitGameSongPatterns target_020304f0
#define ClearGameRules target_0202e7e4
#define DeleteObjectAnimation target_0203039c
#define AppendAnimationFrame target_0202eed8
#define ClearGameBackground target_020302c0
#define ClearAllObjectRules target_0203064c
#define ScriptCmdPrepareWork_bss_021cb860 target_021cb860
#define gSaveWriteRecord target_021cb850
#define KeepSavedCreationCopy target_0202b26c
#define IsCreationHeaderValid target_0202da58
#define StartGameBackground target_0202ea58
#define RemoveRuleActionChecked target_020306b0
#define RemoveObjectAnimationFrame target_02030404
#define ClearAllObjectsRules target_02030688
#define ClearAllGameObjects target_020302ec
#define ReadScriptU8 target_0204c6d4
#define gWorkCreation target_021b5d24
#define gWorkCreationAuthor target_021b5d6c
#define gScriptCommand target_021cc998
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"
#include "wwdiy/script_commands.h"

/* The work work the lesson's creation is loaded into, gSaveManager's second,
 * and the places in it that the code addresses directly. */
#define gLessonWork gWorkCreation
#define gLessonWorkAuthor gWorkCreationAuthor          /* CreationHeader.author */
#define gLessonWorkE000 target_021c3d24            /* + 0xE000 */
#define LESSON_GAME_LENGTH gLessonWorkE000[GAME_LENGTH_SETTING - 0xE000]
#define SAVE_RECORD(save) ((SaveRecord *)(save))
/* Where LoadWholeCreation takes a creation from (enum LoadSource of
 * LoadCreation). */
#define LOAD_SMALL_SLOT 3                          /* the player's, SaveRecord.smallSlots */
#define LOAD_BUILTIN_T 4                           /* the lesson's own, G/T/... */
#define LOAD_BUILTIN_B 7                           /* G/B/Bnn.GP */
extern "C" {
extern u8 gLessonWork[], gLessonWorkAuthor[], gLessonWorkE000[], gSaveManager[];
extern int ScriptCmdPrepareWork_bss_021cb860[SAVE_KINDS];            /* SaveManager.unknown28b3c: the number loaded */
extern u8 *gSaveWriteRecord;                       /* SaveManager.writeRecord */
/* The work game's editing routines: (game, object, rule or animation, ...). */
void LoadWholeCreation(u8 *, u8 *, int, int, int), FreeSavedCreationCopy(u8 *),
    KeepSavedCreationCopy(u8 *, u8 *, int);
int IsCreationHeaderValid(u8 *);
void ClearGameBackground(u8 *);
void StartGameBackground(u8 *);
void DeleteObjectAnimation(u8 *, int, int);
void AppendAnimationFrame(u8 *, int, int);
void InitGameSongPatterns(u8 *);
void ClearObjectRule(u8 *, int, int);
void ClearAllWinConditions(u8 *);
void RemoveRuleActionChecked(u8 *, int, int, int);
void RemoveObjectAnimationFrame(u8 *, int, int, int);
void ClearAllObjectsRules(u8 *);
void ClearAllObjectRules(u8 *, int);
void ClearAllGameObjects(u8 *);
void ClearGameRules(u8 *);
void DeleteObjectArt(u8 *, int);
void SetGameObjectOrder(u8 *, int, int);
}

/* SCRIPT_OP_PREPARE_WORK: gets the creation of a lesson ready for the player. Loads
 * the one saved for this lesson, or the game's own if there is none, keeps a copy
 * of it, and then takes out what the player is to make in the lesson that runs
 * (the case is the script file): the background, an animation, the song, rules,
 * win conditions, whole objects. File 67, the demo of the first job,
 * starts from built-in game B00 with the player's name on it. Operands:
 * kind (enum SaveKind), number. */
extern "C" int ScriptCmdPrepareWork(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 kind = 0, number = 0;
  ReadScriptU8(proc, &kind, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &number, SCRIPT_OPERAND(command, 1));
  if (!proc->waiting) {
    proc->waiting = 1;
    u8 *const work = gLessonWork;
    ScriptCmdPrepareWork_bss_021cb860[kind] = number;
    LoadWholeCreation(gSaveManager, work, kind, LOAD_SMALL_SLOT, number);
    if (!IsCreationHeaderValid(work)) {
      LoadWholeCreation(gSaveManager, work, kind, LOAD_BUILTIN_T, number);
    }
    FreeSavedCreationCopy(gSaveManager);
    KeepSavedCreationCopy(gSaveManager, work, kind);
    switch (gTutorialScript.file) {
    case 0: /* TutG1_1 */
      break;
    case 1: { /* TutG1_2 */
      ClearGameBackground(work);
      StartGameBackground(work);
      break;
    }
    case 2: { /* TutG1_3 */
      DeleteObjectAnimation(work, 0, 0);
      AppendAnimationFrame(work, 0, 0);
      break;
    }
    case 3: { /* TutG1_4 */
      InitGameSongPatterns(work);
      break;
    }
    case 4: { /* TutG1_5 */
      ClearObjectRule(work, 0, 1);
      ClearAllWinConditions(work);
      break;
    }
    case 5: { /* TutG1_6 */
      RemoveRuleActionChecked(work, 0, 1, 2);
      ClearAllWinConditions(work);
      break;
    }
    case 7: { /* TutG2_2 */
      RemoveObjectAnimationFrame(work, 0, 0, 1);
      DeleteObjectAnimation(work, 0, 1);
      AppendAnimationFrame(work, 0, 1);
      break;
    }
    case 8: { /* TutG2_3 */
      DeleteObjectAnimation(work, 0, 1);
      AppendAnimationFrame(work, 0, 1);
      break;
    }
    case 9: { /* TutG2_4 */
      InitGameSongPatterns(work);
      break;
    }
    case 10: { /* TutG2_5 */
      ClearAllObjectsRules(work);
      ClearAllWinConditions(work);
      break;
    }
    case 11: { /* TutG2_6 */
      ClearObjectRule(work, 0, 2);
      ClearAllObjectRules(work, 1);
      ClearAllWinConditions(work);
      break;
    }
    case 12: { /* TutG2_7 */
      ClearObjectRule(work, 0, 2);
      ClearObjectRule(work, 1, 1);
      ClearAllWinConditions(work);
      break;
    }
    case 13: { /* TutG2_8 */
      ClearObjectRule(work, 1, 1);
      break;
    }
    case 15: { /* TutG3_2 */
      SAVE_RECORD(gSaveManager)->blockBank[2] = -1;
      ClearGameBackground(work);
      LESSON_GAME_LENGTH = MICROGAME_LENGTH_SHORT;
      ClearAllGameObjects(work);
      InitGameSongPatterns(work);
      ClearGameRules(work);
      break;
    }
    case 16: { /* TutG3_3 */
      DeleteObjectArt(work, 0);
      DeleteObjectArt(work, 1);
      DeleteObjectArt(work, 2);
      ClearGameRules(work);
      LESSON_GAME_LENGTH = MICROGAME_LENGTH_LONG;
      break;
    }
    case 17: { /* TutG3_4 */
      InitGameSongPatterns(work);
      DeleteObjectArt(work, 2);
      ClearGameRules(work);
      LESSON_GAME_LENGTH = MICROGAME_LENGTH_LONG;
      break;
    }
    case 18: { /* TutG3_5 */
      DeleteObjectArt(work, 2);
      ClearGameRules(work);
      LESSON_GAME_LENGTH = MICROGAME_LENGTH_LONG;
      break;
    }
    case 19: { /* TutG3_6 */
      DeleteObjectArt(work, 2);
      ClearObjectRule(work, 0, 1);
      ClearAllObjectRules(work, 2);
      ClearAllWinConditions(work);
      SetGameObjectOrder(work, 0, 1);
      SetGameObjectOrder(work, 1, 0);
      break;
    }
    case 20: { /* TutG3_7 */
      ClearAllWinConditions(work);
      SetGameObjectOrder(work, 0, 2);
      SetGameObjectOrder(work, 1, 1);
      SetGameObjectOrder(work, 2, 0);
      break;
    }
    case 21: { /* TutG3_8 */
      SetGameObjectOrder(work, 0, 2);
      SetGameObjectOrder(work, 1, 1);
      SetGameObjectOrder(work, 2, 0);
      break;
    }
    case 22: { /* TutR1_1, the record lesson */
      FreeSavedCreationCopy(gSaveManager);
      LoadWholeCreation(gSaveManager, work, kind, LOAD_BUILTIN_T, number);
      break;
    }
    case 23: { /* TutM1_1, the comic lesson */
      FreeSavedCreationCopy(gSaveManager);
      LoadWholeCreation(gSaveManager, work, kind, LOAD_BUILTIN_T, number);
      break;
    }
    case 67: { /* TutSDemoBeit, the demo of the first job */
      FreeSavedCreationCopy(gSaveManager);
      LoadWholeCreation(gSaveManager, work, SAVE_KIND_GAME, LOAD_BUILTIN_B, 0);
      gLessonWork[OFFSET_OF(CreationHeader, author) + SAVE_NAME_BYTES - 1] = 0;
      u8 *name = gSaveManager + OFFSET_OF(SaveRecord, playerName);
      u8 *author = gLessonWorkAuthor;
      if (name)
        for (int i = 0; i < SAVE_NAME_BYTES; i++)
          *author++ = *name++;
      break;
    }
    }
  }
  u8 **const out = &gSaveWriteRecord;
  u8 *edited = gLessonWork;
  ((CreationHeader *)(*out = edited))->origin = CREATION_JOB;
  proc->waiting = 0;
  return 0;
}
