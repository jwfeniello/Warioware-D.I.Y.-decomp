/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define IsObjectRuleSlotUsed target_02030a34
#define ShowSelectionPromptMessage target_02038ab8
#define PlaySoundEffect target_02005ba4
#define ConfigurePromptWindow_02038514 target_02038514
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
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
void ActivateButtonAndPlaySound(void *, int, int, int, int);
int GetMessageString(void *, int);
void SizePromptToText(void *, void *, int, int, int, int, int, int);
void ConfigurePromptActions_02038290(void *, int, s32, s32, u32, u32, u32, u32, u32, u32, u32, u32);
int IsObjectRuleSlotUsed(void *, int, int);
void ShowSelectionPromptMessage(void *, int, void *, int);
void PlaySoundEffect(void *, int);
void ConfigurePromptWindow_02038514(void *, u32, u32, u32, u32);

extern s32 target_021a2ca8;
extern s32 target_021a2ca4;
extern u8 gSaveManagerHigh[];
extern u8 target_021ecd00[];
extern u8 gMessageBank[];
extern Pair gNoCallback;
}

#define E(o) (*(s32 *)(target_021ecd00 + (o)))
#define POS(o) E(o), E((o) + 4) - 0x70
#define NUL gNoCallback.a, gNoCallback.b
#define STATE (*(s16 *)(self + 0x296a))
#define PANEL(id) \
  SizePromptToText(self, self + 0x27f8, GetMessageString(gMessageBank, id), 0x260, 1, 0xb, 0xc, 0x14)

extern "C" void ov012_021e2290_usa_Function(u8 *self, int arg) {
  switch (STATE) {
  case 0:
    if (target_021a2ca8 == 0) {
      ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
      PANEL(0xa000b);
      ConfigurePromptActions_02038290(self, 0, POS(0x118), NUL, NUL, NUL, NUL);
    } else if (IsObjectRuleSlotUsed(*(u8 **)(gSaveManagerHigh + 0xb2c), target_021a2ca8 - 1, 0) == 0) {
      ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
      ShowSelectionPromptMessage(self, 0xa000f, self + 0x27f8, 0x260);
      ConfigurePromptActions_02038290(self, 0, POS(0x158), NUL, POS(0xb0), POS(0x278), NUL);
    } else {
      PlaySoundEffect(self + 0x285c, 3);
      PANEL(0xa0010);
      ConfigurePromptWindow_02038514(self, NUL, NUL);
    }
    break;
  case 1:
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    PANEL(0xa000e);
    ConfigurePromptActions_02038290(self, 0, POS(0x270), NUL, NUL, NUL, NUL);
    break;
  case 2:
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    PANEL(target_021a2ca4 + 0xa000c);
    ConfigurePromptActions_02038290(self, 0, POS(0x130), NUL, NUL, NUL, NUL);
    break;
  }
}
