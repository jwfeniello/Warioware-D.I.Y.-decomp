/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define ConfigurePromptWindow_02038514 target_02038514
#define GetMessageString target_0200c3cc
#define IsUnlockedFlagE616 target_021e9f64
#define IsSceneModeFlagSet_021e9fb8 target_021e9fb8
#define IsUnlockedFlagE618 target_021e9ffc
#define SetAnimationCallback target_0200ee5c
#define gMessageBank target_021a2760
#define IsObjectSlotUsed target_02030964
#define GetFreeObjectTileCount target_0203135c
#define CountUsedObjectSlots target_0203137c
#define ShowSelectionPromptMessage target_02038ab8
#define SizePromptToText target_020388fc
#define IsUnlockedFlag3100 target_021e9e10
#define IsObjectSlotEnabled target_021e9e64
#define IsUnlockedFlagBa70 target_021e9ebc
#define IsUnlockedFlagE615 target_021e9f10
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define DrawEditorPromptBackground target_02038ca0
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Pair {
  u32 a;
  u32 b;
};

extern "C" {
int IsObjectSlotUsed(void *, int);
int GetFreeObjectTileCount(void *);
int CountUsedObjectSlots(void *);
void PlaySoundEffect(void *, int);
void ShowSelectionPromptMessage(void *, int, void *, int);
void ConfigurePromptWindow_02038514(void *, u32, u32, s32, s32);
int GetMessageString(void *, int);
void SizePromptToText(void *, void *, int, int, int, int, int, int);
int IsUnlockedFlagE616(void *);
int IsSceneModeFlagSet_021e9fb8(void *);
int IsUnlockedFlagE618(void *);
int IsUnlockedFlag3100(void *);
int IsObjectSlotEnabled(void *, int);
int IsUnlockedFlagBa70(void *);
int IsUnlockedFlagE615(void *);
void ActivateButtonAndPlaySound(void *, int, int, int, int);
void RestartControlAnimation(void *, int);
void DrawEditorPromptBackground(void *, void *, int);
void ShowControlWithParams(void *, int, int, int, int);
void ResetMenuSoundState(void *, int);
void SetAnimationCallback(void *, int, u32, u32);

extern s32 target_021a2ca8;
extern s32 target_021a2ca4;
extern s32 target_021a2bd4;
extern u8 *target_021cb850;
extern u8 gSaveManagerHigh[];
extern u8 target_021ecd00[];
extern u8 gMessageBank[];
extern u8 target_020ca010[];
extern Pair gNoCallback;
}

#define W(o) (*(s32 *)(self + (o)))
#define E(o) (*(s32 *)(target_021ecd00 + (o)))
#define STATE (*(s16 *)(self + 0x296a))
#define SHOW(r) ActivateButtonAndPlaySound(self, arg, 0, (r) != 0 ? 3 : 1, 0)
#define OPEN(r, o)                                                             \
  do {                                                                         \
    SHOW(r);                                                                   \
    self[0x58] |= 0x80;                                                        \
    RestartControlAnimation(self + 0x38, 8);                                           \
    W(0xec) = E(o);                                                            \
    W(0xf0) = E((o) + 4) - 0x70;                                               \
  } while (0)

extern "C" void ov012_021e1d58_usa_Function(u8 *self, int arg) {
  switch (STATE) {
  case 0: {
    int n = target_021a2ca8 - 1;
    if (n >= 0 && IsObjectSlotUsed(target_021cb850, n) == 0 &&
        GetFreeObjectTileCount(target_021cb850) == 0) {
      PlaySoundEffect(self + 0x285c, 3);
      ShowSelectionPromptMessage(self, 0xa000a, self + 0x27f8, 0x260);
      ConfigurePromptWindow_02038514(self, gNoCallback.a, gNoCallback.b, E(0x388), E(0x38c) - 0x70);
      return;
    }
    break;
  }
  case 2:
    if (target_021a2ca4 == 0) {
      if (CountUsedObjectSlots(*(u8 **)(gSaveManagerHigh + 0xb2c)) == 0) {
        PlaySoundEffect(self + 0x285c, 3);
        int s = GetMessageString(gMessageBank, 0xa0009);
        SizePromptToText(self, self + 0x27f8, s, 0x260, 1, 0xb, 0xc, 0x14);
        ConfigurePromptWindow_02038514(self, gNoCallback.a, gNoCallback.b, gNoCallback.a,
                        gNoCallback.b);
        return;
      }
    } else if (target_021a2ca4 == 1) {
      OPEN(IsUnlockedFlagE616(self), 0x120);
      return;
    }
    break;
  case 3:
    if (target_021a2bd4 == 0) {
      OPEN(IsSceneModeFlagSet_021e9fb8(self), 0x1c0);
      return;
    } else if (target_021a2bd4 == 1) {
      OPEN(IsUnlockedFlagE618(self), 0x2a0);
      DrawEditorPromptBackground(self, self + 0x2578, GetMessageString(gMessageBank, 0xa001d));
      return;
    }
    break;
  }

  switch (STATE) {
  case 0:
    if (target_021a2ca8 == 0) {
      SHOW(IsUnlockedFlag3100(self));
    } else {
      SHOW(IsObjectSlotEnabled(self, target_021a2ca8 - 1));
    }
    break;
  case 1:
    SHOW(IsUnlockedFlagBa70(self));
    break;
  case 2:
    if (target_021a2ca4 == 0) {
      SHOW(IsUnlockedFlagE615(self));
    } else {
      SHOW(IsUnlockedFlagE616(self));
    }
    break;
  case 3:
    if (target_021a2bd4 == 0) {
      SHOW(IsSceneModeFlagSet_021e9fb8(self));
    } else {
      SHOW(IsUnlockedFlagE618(self));
    }
    break;
  }
  ShowControlWithParams(self + 0x1e414, 2, 0x10, 1, 1);
  W(0x1e4c8) = E(0x390);
  W(0x1e4cc) = E(0x394) - 0x70;
  ResetMenuSoundState(target_020ca010, 0x10);
  if (STATE == 0 && target_021a2ca8 != 0) {
    SetAnimationCallback(self + 0xcca4, 0, gNoCallback.a, gNoCallback.b);
    SetAnimationCallback(self + 0xd05c, 0, gNoCallback.a, gNoCallback.b);
  }
}
