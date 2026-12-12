/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferPromptWithSound ov005_021f3474_usa_coord_pairs
#define GetMessageString target_0200c3cc
#define SelectTransferDialogSprites target_021fc8ec
#define PlaySoundEffect target_02005ba4
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec_a296093163
#define StartAlternateTransferPromptAction target_021fc350_a3935904891
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferSceneLayers target_021fa5b0
#define SetTransferPromptCallback target_021fc004
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionPreview target_02201e48
#define ConfigureTransferTransition target_0220276c
#define HideTransferPanel target_02202e40
#define ShowTransferModeIndicator target_0220356c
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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205598;
extern M2C_UNK target_022056f8;
extern M2C_UNK target_02205ca0;
extern s32 target_021a2760;
extern void *target_021a2b90;
s32 target_021f478c(void *, s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
void * SelectTransferDialogSprites(void *, u32);
void PlaySoundEffect(void *, s32);
void SetControlVisibility(void *, s32);
void RestartControlAnimation(void *, u16);
void target_020386ec(void *, void *, s32, s32);
void target_021f3d1c(void *, s32, s32, s32);
void SetTransferBrowserControlsVisibility(void *);
void ConfigureTransferSceneLayers(void *, s32);
void SetTransferPromptCallback(void *, s32, s32, s32);
void target_021fc350(void *, s32, s32);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void DisableAllTransferSlots(void *);
void SetTransferPromptEnabled(void *, s32, s8);
void SetTransferSelectionPreview(void *, s32, s32, u32);
void ConfigureTransferTransition(void *, s32, u8, u8, s32);
void HideTransferPanel(void *);
void ShowTransferModeIndicator(void *, s32, s32);

void ShowTransferPromptWithSound(void *arg0) {
    extern void ConfigurePromptWindow_020386ec(void *, void *, Copy2);
    extern void StartAlternateTransferPromptAction(void *, Copy2);
    Copy2 local_0_2;


    void *temp_r5;

    StartAlternateTransferPromptAction(arg0, M2C_FIELD(&target_02205ca0, const Copy2 *, 0x0));
    temp_r5 = SelectTransferDialogSprites(arg0, 1U);
    ShowTransferMenuPrompt(arg0, GetMessageString(&target_021a2760, 0x70081), temp_r5, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xD80);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    ConfigurePromptWindow_020386ec(arg0, temp_r5, local_0_2);
    PlaySoundEffect(arg0 + 0x4BB80, 0x26);
}
