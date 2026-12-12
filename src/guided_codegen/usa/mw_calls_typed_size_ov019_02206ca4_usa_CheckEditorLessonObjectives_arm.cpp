/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckEditorLessonObjectives ov019_02206ca4_usa_CheckEditorLessonObjectives
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ReadSignedRuleBits target_0202d6f8
#define IsMicrogameTimeUp target_01ffd2b8
#define CheckLessonWinAllThreeOn target_0220843c
#define CheckLessonWinOneEachOn target_02208520
#define CheckLessonWinFirstOffSecondOn target_0220867c
#define CheckLessonWinTwoPatterns target_02208788
#define StartPlaybackVirtual target_01ff9e08
#define StopPlaybackVirtual target_01ff9e28
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define NNS_SndPlayerStopSeqAll target_0208c29c
#define DestructMicrogameEditorScene_021df03c target_021df03c
#define DeletingDestructMicrogameEditorScene_021df938 target_021df938
#define WriteRuleBits target_0202d610
#define ExitEditorSceneAndCommitSave_021e031c target_021e031c
#define UpdateMicrogameEditorFrame target_021e03a4
#define CallMember38Virtual08_021e06b4 target_021e06b4
/* NAMES END */
#pragma always_inline on
// Check the active tutorial objective against the current editor records.
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern "C" {
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
s32 IsMicrogameTimeUp(void *);
s32 ReadSignedRuleBits(s32, s32, s32);
s32 CheckLessonWinAllThreeOn(u8 *);
s32 CheckLessonWinOneEachOn(u8 *);
s32 CheckLessonWinFirstOffSecondOn(u8 *);
s32 CheckLessonWinTwoPatterns(u8 *);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void *DestructMicrogameEditorScene_021df03c(void *);
void *DeletingDestructMicrogameEditorScene_021df938(void *);
void StartPlaybackVirtual(void *);
void StopPlaybackVirtual(void *);
void UpdateMicrogameInputAndSimulation(void *);
void WriteRuleBits(s32, s32, s32, s32);
void NNS_SndPlayerStopSeqAll(s32);
void ExitEditorSceneAndCommitSave_021e031c(void *);
void UpdateMicrogameEditorFrame(void *);
void CallMember38Virtual08_021e06b4(void *);
}
static inline short boundLow(short v, short l) { return v < l ? l : v; }
static inline short boundHigh(short v, short h) { return v > h ? h : v; }

static inline int checkLesson14Placement(int records);
static inline int checkLesson14Placement(int records) {
  if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x44, 2), 0U, 2U) == 1) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0, 4), 0U, 7U) != 1) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 4, 4), 0U, 5U) != 2) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 8, 4), 0U, 1U) != 0) {
    return 0;
  }
  if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xa8, 12, 3), 0, 1) == 0) {
    short x = (s16)ReadSignedRuleBits(records + 0xa8, 22, 10);
    short y = (s16)ReadSignedRuleBits(records + 0xa8, 32, 10);
    if (x <= -16)
      return 1;
    if (y <= -16)
      return 1;
    if (x >= 208)
      return 1;
    if (y >= 144)
      return 1;
  } else if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xa8, 12, 3), 0, 1) ==
             1) {
    short x1 = (s16)ReadSignedRuleBits(records + 0xa8, 22, 10);
    short y1 = (s16)ReadSignedRuleBits(records + 0xa8, 32, 10);
    short x2 = (s16)ReadSignedRuleBits(records + 0xa8, 42, 10);
    short y2 = (s16)ReadSignedRuleBits(records + 0xa8, 52, 10);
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
extern "C" int CheckEditorLessonObjectives(u8 *editor) {
  s16 originalBottom;
  s16 originalLeft;
  s16 originalTop;
  s16 originalRight;
  s32 records;
  s32 var_r0;
  s32 var_r0_10;
  s32 var_r0_11;
  s32 var_r0_12;
  s32 var_r0_13;
  s32 var_r0_14;
  s32 var_r0_15;
  s32 var_r0_16;
  s32 var_r0_17;
  s32 var_r0_18;
  s32 var_r0_20;
  s32 var_r0_21;
  s32 var_r0_22;
  s32 var_r0_23;
  s32 var_r0_24;
  s32 var_r0_26;
  s32 var_r0_27;
  s32 var_r0_2;
  s32 var_r0_3;
  s32 var_r0_4;
  s32 var_r0_5;
  s32 var_r0_6;
  s32 var_r0_7;
  s32 var_r0_9;
  u32 lesson;

  lesson = M2C_FIELD(&target_021cad24, s32 *, 0xB54) + 1;
  M2C_FIELD(editor, s16 *, 0x5ED00) = -1;
  M2C_FIELD(editor, s16 *, 0x5ED02) = -1;
  StartPlaybackVirtual(editor + 0x2B99C);
  StopPlaybackVirtual(editor + 0x2B99C);
  while (IsMicrogameTimeUp(editor + 0x2B99C) == 0) {
    UpdateMicrogameInputAndSimulation(editor + 0x2B99C);
  }
  NNS_SndPlayerStopSeqAll(0);
  records = M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89;
  switch (lesson) {
  case 0:
    break;
  case 1:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0, 4), 0U, 6U) != 3) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 4, 2), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0x32, 2), 0U, 1U) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 6, 4), 0U, 0xEU) == 1) {
      var_r0 = 1;
    } else {
      var_r0 = 0;
    }
    return var_r0;
  case 2:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0xC, 8), 0U, 3U) == 1) {
      var_r0_2 = 1;
    } else {
      var_r0_2 = 0;
    }
    return var_r0_2;
  case 3:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x78, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x78, 0, 4), 0U, 6U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x78, 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ReadSignedRuleBits(records + 0x78, 0xC, 8) == 0x18) {
      var_r0_3 = 1;
    } else {
      var_r0_3 = 0;
    }
    return var_r0_3;
  case 4:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x78, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x78, 0, 4), 0U, 6U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x78, 4, 2), 0U, 1U) == 1) {
      var_r0_4 = 1;
    } else {
      var_r0_4 = 0;
    }
    return var_r0_4;
  case 5:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3C0, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3C0, 0, 4), 0U, 6U) != 6) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3C0, 4, 8), 0U, 5U) == 0) {
      var_r0_5 = 1;
    } else {
      var_r0_5 = 0;
    }
    return var_r0_5;
  case 6:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x138, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x138, 0, 4), 0U, 7U) != 6) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x138, 4, 8), 0U, 3U) == 1) {
      var_r0_6 = 1;
    } else {
      var_r0_6 = 0;
    }
    return var_r0_6;
  case 7:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 4, 4), 0U, 5U) != 3) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 8, 4), 0U, 0xEU) == 1) {
      var_r0_7 = 1;
    } else {
      var_r0_7 = 0;
    }
    return var_r0_7;
  case 8:
    return CheckLessonWinAllThreeOn(editor);
  case 9:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0, 4), 0U, 6U) != 3) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 4, 2), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0x32, 2), 0U, 1U) !=
        1) {
      return 0;
    }
    {
      int x = M2C_FIELD(editor, int *, 0x2b9f4) / 4096;
      int y = M2C_FIELD(editor, int *, 0x2b9f8) / 4096;
      if (x < 500)
        return 0;
      if (y < 110)
        return 0;
      return y <= 118;
    }
  case 10:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 4, 8), 0U, 1U) == 1) {
      var_r0_9 = 1;
    } else {
      var_r0_9 = 0;
    }
    return var_r0_9;
  case 11:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x348, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x348, 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x348, 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x348, 0x10, 8), 0U, 3U) ==
        0) {
      var_r0_10 = 1;
    } else {
      var_r0_10 = 0;
    }
    return var_r0_10;
  case 12:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x350, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x350, 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x350, 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x350, 0x10, 8), 0U, 3U) ==
        1) {
      var_r0_11 = 1;
    } else {
      var_r0_11 = 0;
    }
    return var_r0_11;
  case 13:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF8, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF8, 0, 4), 0U, 6U) != 6) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF8, 4, 8), 0U, 5U) == 5) {
      var_r0_12 = 1;
    } else {
      var_r0_12 = 0;
    }
    return var_r0_12;
  case 14:
    return checkLesson14Placement(records);
  case 15:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x378, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x378, 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x378, 4, 4), 0U, 5U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x378, 8, 4), 0U, 1U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x378, 0x12, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if ((s16)ReadSignedRuleBits(records + 0x378, 0x16, 0xA) != 0x60) {
      return 0;
    }
    if ((s16)ReadSignedRuleBits(records + 0x378, 0x20, 0xA) == 0x40) {
      var_r0_13 = 1;
    } else {
      var_r0_13 = 0;
    }
    return var_r0_13;
  case 16:
    return CheckLessonWinOneEachOn(editor);
  case 17:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x1E8, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x1E8, 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x1E8, 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x1E8, 0xC, 8), 0U, 3U) ==
        3) {
      var_r0_14 = 1;
    } else {
      var_r0_14 = 0;
    }
    return var_r0_14;
  case 18:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 0, 4), 0U, 6U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xF0, 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ReadSignedRuleBits(records + 0xF0, 0xC, 8) == 0x20) {
      var_r0_15 = 1;
    } else {
      var_r0_15 = 0;
    }
    return var_r0_15;
  case 19:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x80, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x80, 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x80, 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x80, 0x10, 8), 0U, 3U) ==
        3) {
      var_r0_16 = 1;
    } else {
      var_r0_16 = 0;
    }
    return var_r0_16;
  case 20:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0, 4), 0U, 7U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 4, 8), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0xC, 8), 0U, 3U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x14, 8), 0U, 2U) ==
        1) {
      var_r0_17 = 1;
    } else {
      var_r0_17 = 0;
    }
    return var_r0_17;
  case 21:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3C, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x30, 0xC, 8), 0U, 3U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3C, 0, 4), 0U, 7U) != 7) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(records + 0x3C, 0x11, 0xA) <= -0x18) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(records + 0x3C, 0x11, 0xA) >= 0xD8) {
      return 0;
    }
    if ((s16)ReadSignedRuleBits(records + 0x3C, 0x1B, 0xA) == 0x50) {
      var_r0_18 = 1;
    } else {
      var_r0_18 = 0;
    }
    return var_r0_18;
  case 22:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 4, 4), 0U, 5U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 8, 4), 0U, 3U) != 2) {
      return 0;
    }
    {
      short x1 = (s16)ReadSignedRuleBits(records + 0xa8, 15, 10);
      short y1 = (s16)ReadSignedRuleBits(records + 0xa8, 25, 10);
      short x2 = (s16)ReadSignedRuleBits(records + 0xa8, 35, 10);
      short y2 = (s16)ReadSignedRuleBits(records + 0xa8, 45, 10);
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
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 4, 4), 0U, 5U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x20, 0xA), 0U, 4U) <=
        1U) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 8, 4), 0U, 0xEU) != 1) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(records + 0xA8, 0xC, 0xA) <= 0x5C) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(records + 0xA8, 0xC, 0xA) >= 0x64) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(records + 0xA8, 0x16, 0xA) <= 0x68) {
      return 0;
    }
    if ((s32)(s16)ReadSignedRuleBits(records + 0xA8, 0x16, 0xA) < 0x74) {
      var_r0_20 = 1;
    } else {
      var_r0_20 = 0;
    }
    return var_r0_20;
  case 24:
    return CheckLessonWinFirstOffSecondOn(editor);
  case 25:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x258, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x258, 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x258, 0xC, 4), 0U, 0xEU) !=
        0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x258, 0x10, 8), 0U, 3U) ==
        1) {
      var_r0_21 = 1;
    } else {
      var_r0_21 = 0;
    }
    return var_r0_21;
  case 26:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x260, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x260, 0, 4), 0U, 6U) != 5) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x260, 4, 8), 0U, 1U) == 1) {
      var_r0_22 = 1;
    } else {
      var_r0_22 = 0;
    }
    return var_r0_22;
  case 27:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x80, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x80, 0, 4), 0U, 6U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x80, 4, 8), 0U, 1U) != 1) {
      return 0;
    }
    if (ReadSignedRuleBits(records + 0x80, 0xC, 8) != 0) {
      return 0;
    }
    if (ReadSignedRuleBits(records + 0x80, 0x14, 8) == 2) {
      var_r0_23 = 1;
    } else {
      var_r0_23 = 0;
    }
    return var_r0_23;
  case 28:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x710, 0x34, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x710, 0, 4), 0U, 6U) != 4) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x710, 0xC, 4), 0U, 0xEU) !=
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x710, 0x10, 8), 0U, 3U) ==
        1) {
      var_r0_24 = 1;
    } else {
      var_r0_24 = 0;
    }
    return var_r0_24;
  case 29: // Check the portion of the target rectangle inside the lesson
           // bounds.
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x300, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x30C, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x30C, 0, 4), 0U, 7U) != 7) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x30C, 4, 3), 0U, 1U) != 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x30C, 7, 3), 0U, 1U) != 1) {
      return 0;
    }
    originalLeft = (s16)ReadSignedRuleBits(records + 0x30C, 0x11, 0xA);
    originalTop = (s16)ReadSignedRuleBits(records + 0x30C, 0x1B, 0xA);
    originalRight = (s16)ReadSignedRuleBits(records + 0x30C, 0x25, 0xA);
    originalBottom = (s16)ReadSignedRuleBits(records + 0x30C, 0x2F, 0xA);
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
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3F0, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3F0, 0, 4), 0U, 7U) != 2) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0x3F0, 4, 8), 0U, 1U) == 1) {
      var_r0_26 = 1;
    } else {
      var_r0_26 = 0;
    }
    return var_r0_26;
  case 31:
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0x44, 2), 0U, 2U) ==
        1) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 0, 4), 0U, 7U) != 1) {
      return 0;
    }
    if (M2C_FIELD(editor, s32 *, 0x2E454) == 0) {
      return 0;
    }
    if (M2C_FIELD(editor, s32 *, 0x30E68) == 0) {
      return 0;
    }
    if (M2C_FIELD(editor, s32 *, 0x3387C) == 0) {
      return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 4, 4), 0U, 5U) == 0) {
      return 1;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(records + 0xA8, 4, 4), 0U, 5U) == 5) {
      var_r0_27 = 1;
    } else {
      var_r0_27 = 0;
    }
    return var_r0_27;
  case 32:
    return CheckLessonWinTwoPatterns(editor);
  }
  return 0;
}