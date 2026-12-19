/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerDeleteButton ov012_021e2290_usa_Function
#define ShowButtonStateAndPlaySound target_02037bd4
#define ShowPromptChoice2 target_02038290
#define gMakerArtItem target_021a2ca8
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define IsObjectRuleSlotUsed target_02030a34
#define SetLargePromptLayoutMessage target_02038ab8
#define PlaySoundEffect target_02005ba4
#define ShowPromptSingleA target_02038514
#define gMakerAssemblyItem target_021a2ca4
#define gSaveManagerHigh target_021cad24
#define gMakerCallbacks target_021ecd00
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
void ShowButtonStateAndPlaySound(void *, int, int, int, int);
int GetMessageString(void *, int);
void SizePromptToText(void *, void *, int, int, int, int, int, int);
void ShowPromptChoice2(void *, int, s32, s32, u32, u32, u32, u32, u32, u32, u32, u32);
int IsObjectRuleSlotUsed(void *, int, int);
void SetLargePromptLayoutMessage(void *, int, void *, int);
void PlaySoundEffect(void *, int);
void ShowPromptSingleA(void *, u32, u32, u32, u32);

extern s32 gMakerArtItem;
extern s32 gMakerAssemblyItem;
extern u8 gSaveManagerHigh[];
extern u8 gMakerCallbacks[];
extern u8 gMessageBank[];
extern Pair gNoCallback;
}

#define E(o) (*(s32 *)(gMakerCallbacks + (o)))
#define POS(o) E(o), E((o) + 4) - 0x70
#define NUL gNoCallback.a, gNoCallback.b
#define STATE (*(s16 *)(self + 0x296a))
#define PANEL(id) \
  SizePromptToText(self, self + 0x27f8, GetMessageString(gMessageBank, id), 0x260, 1, 0xb, 0xc, 0x14)

/* The Delete button: asks before deleting the chosen part ("Delete this
 * background?", "Delete this object?", "Delete this phrase?", "Delete this
 * AI?", "Delete this command message?"). An object with AI is refused: "This
 * object already has AI set, so you can't delete it!". */
extern "C" void PressMakerDeleteButton(u8 *self, int arg) {
  switch (STATE) {
  case 0:
    if (gMakerArtItem == 0) {
      ShowButtonStateAndPlaySound(self, arg, 0, 1, 0);
      PANEL(0xa000b);
      ShowPromptChoice2(self, 0, POS(0x118), NUL, NUL, NUL, NUL);
    } else if (IsObjectRuleSlotUsed(*(u8 **)(gSaveManagerHigh + 0xb2c), gMakerArtItem - 1, 0) == 0) {
      ShowButtonStateAndPlaySound(self, arg, 0, 1, 0);
      SetLargePromptLayoutMessage(self, 0xa000f, self + 0x27f8, 0x260);
      ShowPromptChoice2(self, 0, POS(0x158), NUL, POS(0xb0), POS(0x278), NUL);
    } else {
      PlaySoundEffect(self + 0x285c, 3);
      PANEL(0xa0010);
      ShowPromptSingleA(self, NUL, NUL);
    }
    break;
  case 1:
    ShowButtonStateAndPlaySound(self, arg, 0, 1, 0);
    PANEL(0xa000e);
    ShowPromptChoice2(self, 0, POS(0x270), NUL, NUL, NUL, NUL);
    break;
  case 2:
    ShowButtonStateAndPlaySound(self, arg, 0, 1, 0);
    PANEL(gMakerAssemblyItem + 0xa000c);
    ShowPromptChoice2(self, 0, POS(0x130), NUL, NUL, NUL, NUL);
    break;
  }
}
