/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPromptTransition_021f6c4c ov005_021f6c4c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SaveTransferSlotSettings ov005_021f7f50_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetTransferSlotEnabled target_0220185c
#define SaveTransferChanges target_021f8284
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPromptCallback target_021fc004_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
#define HideTransferPromptAndRestart target_021fbd50_a1051944562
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
extern M2C_UNK target_02205460;
extern M2C_UNK target_02205500;
void SaveTransferChanges(void *);
void ShowTransferModePanelLayout(void *, u32);
void target_021fbd50(void *, s32, u8, s32, s32);
void target_021fc004(void *, s32, s32, s32);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void target_0220276c(void *, s32, u8, u8, s32);

void OpenTransferPromptTransition_021f6c4c(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205500, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void SaveTransferSlotSettings(void *arg0, s32 arg1) {
    extern void HideTransferPromptAndRestart();
    s32 outgoing_0;

    SaveTransferChanges(arg0);
    ShowTransferModePanelLayout(arg0, 7U);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    M2C_FIELD(arg0, u8 *, 0x3218) = (u8) (M2C_FIELD(arg0, u8 *, 0x3218) & ~1);
    outgoing_0 = 0;
    HideTransferPromptAndRestart(arg0, arg1, M2C_FIELD(&target_02205460, const Copy2 *, 0x0), outgoing_0);
}

