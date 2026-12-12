/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementTransferCountAndPrompt ov005_021e5570_usa_shared_context
#define SetTransferPromptCallback target_021fc004_a2268080218
#define ConfigureTransferTransition target_0220276c_a1051944562
#define GetMessageString target_0200c3cc
#define SelectTransferDialogSprites target_021fc8ec
#define PlaySoundEffect target_02005ba4
#define ConfigurePromptWindow_020386ec target_020386ec
#define StartTransferPromptWithSound target_021fb6cc
#define ShowTransferMenuPrompt target_021fcb2c
#define RequestTransferChannelItem target_021ff748
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferWidgetAnimations target_022025a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct {
  u32 word[2];
} Copy2;
typedef struct {
  u32 word[3];
} Copy3;
typedef struct {
  u32 word[4];
} Copy4;
typedef struct {
  u32 word[5];
} Copy5;
typedef struct {
  u32 word[6];
} Copy6;
typedef struct {
  u32 word[7];
} Copy7;
typedef struct {
  u32 word[8];
} Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206030;
extern M2C_UNK target_02206080;
extern s32 target_021a2760;
extern u32 target_021a59e4;
s8 *GetMessageString(M2C_UNK *, s32);
void *SelectTransferDialogSprites(void *, u32);
void PlaySoundEffect(void *, s32);
void ConfigurePromptWindow_020386ec(void *, void *, s32, s32);
void StartTransferPromptWithSound(void *);
void target_021fc004(void *, s32, s32, s32);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);
void RequestTransferChannelItem(void *, s8);
void RefreshTransferPanelEntrySprites(void *, void *, s32, s32);
void SetTransferWidgetAnimations(void *, u32);
void target_0220276c(void *, s32, u8, u8, s32);

void IncrementTransferCountAndPrompt(void *arg0) {
  u32 *context = &target_021a59e4;

  extern void SetTransferPromptCallback(void *, s32, Copy2);
  extern void ConfigureTransferTransition();
  u32 temp_r0;

  temp_r0 = (*context) + 1;
  (*context) = temp_r0;
  if (temp_r0 > 0x270FU) {
    (*context) = 0x270F;
  }
  M2C_FIELD(&target_021cad24, s8 *, 0xB08) = 1;
  ConfigureTransferTransition(
      arg0, M2C_FIELD(&target_02206080, const Copy2 *, 0x0), 1U, 1, 1);
  SetTransferPromptCallback(arg0, 0,
                              M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}
