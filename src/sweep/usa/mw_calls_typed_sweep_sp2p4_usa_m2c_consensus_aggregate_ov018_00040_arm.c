/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTrackSettingsPrompt ov018_021e6054_usa_m2c_consensus_sweep_sp2p4_aggregate
#define IsSoundSlotEnabled target_021ec084
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define MemCopyAsm target_020956d8
#define SelectInstrumentEditingTab target_021e5240
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define DrawPromptWindowFrame target_021ea640
#define SetPromptMessageAndShow target_021f8570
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
extern s32 target_021a2bac;
extern s32 target_021a2c50;
extern void *target_021a2c4c;
s32 IsSoundSlotEnabled(void);
void SetControlVisibility(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void MemCopyAsm(void *, u32, u32);
void SelectInstrumentEditingTab(void *, void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void DrawPromptWindowFrame(void *);
void SetPromptMessageAndShow(void *, void *, s16, s32);

void OpenTrackSettingsPrompt(void *arg0, void *arg1) {
    if (IsSoundSlotEnabled() != 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    SetSoundEditorPanelFlags_021e6f48(arg0, 1);
    SetControlVisibility(arg0 + 0x4924, 0);
    MemCopyAsm((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)), (u32) (arg0 + 0x2BBD1), 0x114U);
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x2B740) - 1) <= 1U) {
        SelectInstrumentEditingTab(arg0, arg0 + 0x44D4);
    }
    AnimatePromptTextFromTable(arg0, arg1, 0, -1);
    DrawPromptWindowFrame(arg0);
    SetPromptMessageAndShow(arg0 + 0x2CFB4, arg0 + 0x24E8, 0x300, 0x120002);
    M2C_FIELD(arg0, s8 *, 0x2BE68) = 1;
    if (target_021a2c4c != NULL) {
        M2C_FIELD(target_021a2c4c, s16 *, 0x10) = 1;
    }
}

