/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPreviewPageAndAnimate ov013_021e00c4_usa_related_routine
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define SelectPreviewScenePage target_021e0110
#define SetAnimationCallback target_0200ee5c_a2268080218
#define GetMessageString target_0200c3cc
#define SelectTransferDialogSprites target_021fc8ec
#define PlaySoundEffect target_02005ba4
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetTransferPromptCallback target_021fc004
#define ShowTransferMenuPrompt target_021fcb2c
#define RequestTransferChannelItem target_021ff748
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferWidgetAnimations target_022025a8
#define ConfigureTransferTransition target_0220276c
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
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02204fa0;
extern M2C_UNK SceneThunk_CallMember38Virtual08_021e3440;
extern M2C_UNK target_02206030;
extern M2C_UNK target_02206080;
extern s32 target_021a2760;
extern u32 target_021a59e4;
s8 * GetMessageString(M2C_UNK *, s32);
void * SelectTransferDialogSprites(void *, u32);
void PlaySoundEffect(void *, s32);
void ConfigurePromptWindow_020386ec(void *, void *, s32, s32);
void SelectPreviewScenePage(void *);
void SetTransferPromptCallback(void *, s32, s32, s32);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);
void RequestTransferChannelItem(void *, s8);
void RefreshTransferPanelEntrySprites(void *, void *, s32, s32);
void SetTransferWidgetAnimations(void *, u32);
void ConfigureTransferTransition(void *, s32, u8, u8, s32);

void SelectPreviewPageAndAnimate(void *arg0)
{
  extern void SetAnimationCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  SelectPreviewScenePage(arg0);
  *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&SceneThunk_CallMember38Virtual08_021e3440)) + 0));
  *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&SceneThunk_CallMember38Virtual08_021e3440)) + 4))) - 0x70;
  SetAnimationCallback((u8 *)arg0+0x6470, 0, local_0_2);
}
