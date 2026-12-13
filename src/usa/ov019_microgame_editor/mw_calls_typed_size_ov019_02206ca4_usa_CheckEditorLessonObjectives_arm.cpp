/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckEditorLessonObjectives ov019_02206ca4_usa_CheckEditorLessonObjectives
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ReadSignedRuleBits target_0202d6f8
#define gSaveManagerHigh target_021cad24
#define IsMicrogameTimeUp target_01ffd2b8
#define PauseMicrogame target_01ff9e08
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define CheckLessonWinAllThreeOn target_0220843c
#define CheckLessonWinOneEachOn target_02208520
#define CheckLessonWinFirstOffSecondOn target_0220867c
#define CheckLessonWinTwoPatterns target_02208788
#define ResumeMicrogame target_01ff9e28
#define NNS_SndPlayerStopSeqAll target_0208c29c
/* NAMES END */
#pragma always_inline on
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern "C" {
extern s32 gSaveManagerHigh;
s32 IsMicrogameTimeUp(void *);
s32 ReadSignedRuleBits(s32, s32, s32);
s32 CheckLessonWinAllThreeOn(MicrogameEditor *);
s32 CheckLessonWinOneEachOn(MicrogameEditor *);
s32 CheckLessonWinFirstOffSecondOn(MicrogameEditor *);
s32 CheckLessonWinTwoPatterns(MicrogameEditor *);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void PauseMicrogame(void *);
void ResumeMicrogame(void *);
void UpdateMicrogameInputAndSimulation(void *);
void NNS_SndPlayerStopSeqAll(s32);
}

/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850), and the lesson
 * number (0-based) at data_021cad24 + 0xB54. */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))
#define LESSON_NUMBER (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB54))
/* Byte addresses of a condition or action in the packed rules (SavedRules),
 * relative to `records`. */
#define CONDITION(object, rule, slot) \
  (records + (object) * GAME_RULES_PER_OBJECT + (rule) * GAME_RULE_SIZE + (slot) * GAME_CONDITION_SIZE)
#define ACTION(object, rule, slot) \
  (records + (object) * GAME_RULES_PER_OBJECT + (rule) * GAME_RULE_SIZE + \
   6 * GAME_CONDITION_SIZE + (slot) * GAME_ACTION_SIZE)

static inline int checkLesson14Placement(int records);
/* Lesson 14: action 0 of object 0's rule 1 must be enabled, kind 1 with
 * mode 2 and no target object, and its position (or the centre of its
 * area) must be off the stage: x or y up to -16, x from 208, y from 144. */
static inline int checkLesson14Placement(int records) {
  if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x44, 2), 0U, 2U) == 1) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0, 4), 0U, 7U) != 1) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 4, 4), 0U, 5U) != 2) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 8, 4), 0U, 1U) != 0) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 12, 3), 0, 1) == 0) {
    short x = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 22, 10);
    short y = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 32, 10);
    if (x <= -16)
      return 1;
    if (y <= -16)
      return 1;
    if (x >= 208)
      return 1;
    if (y >= 144)
      return 1;
  } else if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 12, 3), 0, 1) ==
             1) {
    short x1 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 22, 10);
    short y1 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 32, 10);
    short x2 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 42, 10);
    short y2 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 52, 10);
    int x = (x1 + x2) / 2;
    if (x < -16)
      return 1;
    int y = (y1 + y2) / 2;
    if (y < -16)
      return 1;
    if (x >= 208)
      return 1;
    if (y >= 144)
      return 1;
  }
  return 0;
}
/* Runs the edited game to its end without input (PauseMicrogame,
 * then UpdateMicrogameInputAndSimulation until IsMicrogameTimeUp) with the
 * stage cursor off, stops the music, then checks the current lesson's
 * goal: mostly that one condition or action of the template is enabled
 * again (its bits 52-53 or 68-69 not 1) and set to the asked kind and
 * values; lessons 9 and 31 also read the objects after the run, lessons
 * 8, 16, 24 and 32 check the win conditions. Returns 1 when it is met. */
extern "C" int CheckEditorLessonObjectives(MicrogameEditor *editor) {
  s16 originalBottom;
  s16 originalLeft;
  s16 originalTop;
  s16 originalRight;
  s32 records;
  s32 met;
  u32 lesson;

  lesson = LESSON_NUMBER + 1;
  editor->stageDisplay.cursorX = -1;
  editor->stageDisplay.cursorY = -1;
  PauseMicrogame(&editor->runtime);
  ResumeMicrogame(&editor->runtime);
  while (IsMicrogameTimeUp(&editor->runtime) == 0) {
    UpdateMicrogameInputAndSimulation(&editor->runtime);
  }
  NNS_SndPlayerStopSeqAll(0);
  records = EDITED_GAME + GAME_RULES;
  switch (lesson) {
  case 0:
    break;
  case 1:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0, 4), 0U, 6U) != 3) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 4, 2), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0x32, 2), 0U, 1U) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 6, 4), 0U, 0xEU) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 2:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0xC, 8), 0U, 3U) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 3:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 0), 0, 4), 0U, 6U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 0), 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ReadSignedRuleBits(CONDITION(0, 1, 0), 0xC, 8) == 0x18) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 4:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 0), 0, 4), 0U, 6U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 0), 4, 2), 0U, 1U) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 5:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 2, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 2, 0), 0, 4), 0U, 6U) != 6) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 2, 0), 4, 8), 0U, 5U) == 0) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 6:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 2, 2), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 2, 2), 0, 4), 0U, 7U) != 6) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 2, 2), 4, 8), 0U, 3U) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 7:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 4, 4), 0U, 5U) != 3) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 8, 4), 0U, 0xEU) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 8:
    return CheckLessonWinAllThreeOn(editor);
  case 9:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0, 4), 0U, 6U) != 3) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 4, 2), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0x32, 2), 0U, 1U) !=
        1) {
      return 0;
    }
    {
      int x = editor->runtime.objects[0].x / 4096;
      int y = editor->runtime.objects[0].y / 4096;
      if (x < 500)
        return 0;
      if (y < 110)
        return 0;
      return y <= 118;
    }
  case 10:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 4, 8), 0U, 1U) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 11:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 0), 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 0), 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 0), 0x10, 8), 0U, 3U) ==
        0) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 12:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 1), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 1), 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 1), 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(1, 1, 1), 0x10, 8), 0U, 3U) ==
        1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 13:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 1), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 1), 0, 4), 0U, 6U) != 6) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 1), 4, 8), 0U, 5U) == 5) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 14:
    return checkLesson14Placement(records);
  case 15:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 1, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 1, 0), 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 1, 0), 4, 4), 0U, 5U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 1, 0), 8, 4), 0U, 1U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 1, 0), 0x12, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if ((s16)ReadSignedRuleBits(ACTION(1, 1, 0), 0x16, 0xA) != 0x60) {
      return 0;
    }
    if ((s16)ReadSignedRuleBits(ACTION(1, 1, 0), 0x20, 0xA) == 0x40) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 16:
    return CheckLessonWinOneEachOn(editor);
  case 17:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 4, 1), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 4, 1), 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 4, 1), 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 4, 1), 0xC, 8), 0U, 3U) ==
        3) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 18:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 0, 4), 0U, 6U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 2, 0), 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ReadSignedRuleBits(CONDITION(0, 2, 0), 0xC, 8) == 0x20) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 19:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 1), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 1), 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 1), 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 1), 0x10, 8), 0U, 3U) ==
        3) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 20:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0, 4), 0U, 7U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0xC, 8), 0U, 3U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x14, 8), 0U, 2U) ==
        1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 21:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 0, 1), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 0, 0), 0xC, 8), 0U, 3U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 0, 1), 0, 4), 0U, 7U) != 7) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(ACTION(0, 0, 1), 0x11, 0xA) <= -0x18) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(ACTION(0, 0, 1), 0x11, 0xA) >= 0xD8) {
      return 0;
    }
    if ((s16)ReadSignedRuleBits(ACTION(0, 0, 1), 0x1B, 0xA) == 0x50) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 22:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 4, 4), 0U, 5U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 8, 4), 0U, 3U) != 2) {
      return 0;
    }
    {
      short x1 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 15, 10);
      short y1 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 25, 10);
      short x2 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 35, 10);
      short y2 = (s16)ReadSignedRuleBits(ACTION(0, 1, 0), 45, 10);
      if (x1 <= 52)
        return 0;
      if (x1 >= 60)
        return 0;
      if (x2 <= 131)
        return 0;
      if (x2 >= 139)
        return 0;
      if (y2 - y1 >= 32)
        return 0;
      int center = (y1 + y2) / 2;
      if (center <= 73)
        return 0;
      return center < 85;
    }
  case 23:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 4, 4), 0U, 5U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x20, 0xA), 0U, 4U) <=
        1U) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 8, 4), 0U, 0xEU) != 1) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(ACTION(0, 1, 0), 0xC, 0xA) <= 0x5C) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(ACTION(0, 1, 0), 0xC, 0xA) >= 0x64) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(ACTION(0, 1, 0), 0x16, 0xA) <= 0x68) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(ACTION(0, 1, 0), 0x16, 0xA) < 0x74) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 24:
    return CheckLessonWinFirstOffSecondOn(editor);
  case 25:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 5, 0), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 5, 0), 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 5, 0), 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 5, 0), 0x10, 8), 0U, 3U) ==
        1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 26:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 5, 1), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 5, 1), 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 5, 1), 4, 8), 0U, 1U) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 27:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 1), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 1), 0, 4), 0U, 6U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(0, 1, 1), 4, 8), 0U, 1U) != 1) {
      return 0;
    }
    if (ReadSignedRuleBits(CONDITION(0, 1, 1), 0xC, 8) != 0) {
      return 0;
    }
    if (ReadSignedRuleBits(CONDITION(0, 1, 1), 0x14, 8) == 2) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 28:
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(2, 3, 1), 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(2, 3, 1), 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(2, 3, 1), 0xC, 4), 0U, 0xEU) !=
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(CONDITION(2, 3, 1), 0x10, 8), 0U, 3U) ==
        1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 29: // Check the portion of the target rectangle inside the lesson
           // bounds.
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 0, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 0, 1), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 0, 1), 0, 4), 0U, 7U) != 7) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 0, 1), 4, 3), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 0, 1), 7, 3), 0U, 1U) != 1) {
      return 0;
    }
    originalLeft = (s16)ReadSignedRuleBits(ACTION(1, 0, 1), 0x11, 0xA);
    originalTop = (s16)ReadSignedRuleBits(ACTION(1, 0, 1), 0x1B, 0xA);
    originalRight = (s16)ReadSignedRuleBits(ACTION(1, 0, 1), 0x25, 0xA);
    originalBottom = (s16)ReadSignedRuleBits(ACTION(1, 0, 1), 0x2F, 0xA);
    {
      short x1 = originalLeft;
      short y1 = originalTop;
      short x2 = originalRight;
      short y2 = originalBottom;
      if (x1 < 96)
        x1 = 96;
      if (x2 > 192)
        x2 = 192;
      if (y1 < 0)
        y1 = 0;
      if (y2 > 128)
        y2 = 128;
      int area = (x2 - x1 + 1) * (y2 - y1 + 1);
      if (area < 16)
        return 0;
      int half = ((originalRight - originalLeft + 1) *
                  (originalBottom - originalTop + 1)) /
                 2;
      if (area <= half * 14 / 16)
        return 0;
      return area < half * 18 / 16;
    }
  case 30:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 2, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 2, 0), 0, 4), 0U, 7U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(1, 2, 0), 4, 8), 0U, 1U) == 1) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 31:
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (editor->runtime.objects[1].art == 0) {
      return 0;
    }
    if (editor->runtime.objects[2].art == 0) {
      return 0;
    }
    if (editor->runtime.objects[3].art == 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 4, 4), 0U, 5U) == 0) {
      return 1;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(ACTION(0, 1, 0), 4, 4), 0U, 5U) == 5) {
      met = 1;
    } else {
      met = 0;
    }
    return met;
  case 32:
    return CheckLessonWinTwoPatterns(editor);
  }
  return 0;
}