/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAnim5720 ov005_021f1b8c_usa_m2c_objects_sweep_sp2p4_args
#define PlayTransferPromptSequenceA ov005_021f1bc0_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferSelectionMessage ov005_021f2088_usa_m2c_objects_sweep_sp2p4_args
#define LoadTransferScreenAndPrompt56b0 ov005_021f2230_usa_m2c_objects_sweep_sp2p4_args
#define LoadTransferScreenAndPrompt55d0 ov005_021f2260_usa_m2c_objects_sweep_sp2p4_args
#define LoadTransferScreenAndPrompt56a0 ov005_021f2290_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define LoadTransferScreenAssets target_021ef884
#define StartTransferPromptAnimation target_02202800
#define ConfigureTransferSelectionBindings target_021f9d50
#define SetTransferDialogText target_021fc71c
#define DisableAllTransferSlots target_0220193c
#define GetMessageString target_0200c3cc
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
M2C_UNK LoadTransferScreenAssets();
M2C_UNK ConfigureTransferSelectionBindings();
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferDialogText();
M2C_UNK DisableAllTransferSlots();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022055d0;
extern M2C_UNK target_022056a0;
extern M2C_UNK target_022056b0;
extern M2C_UNK target_02205718;
extern M2C_UNK target_02205720;
extern M2C_UNK target_02205760;
extern s32 target_021a2b80;
s32 GetMessageString();

void StartTransferPromptAnim5720(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205720, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void PlayTransferPromptSequenceA(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205718, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205760, const Copy2 *, 0x0), 0);
}

void ShowTransferSelectionMessage(void *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    target_021a2b80 = 0;
    ConfigureTransferSelectionBindings(arg0, 1, arg1, arg2, arg3, M2C_FIELD(&target_02204fa0, const Copy2 *, 0x738), M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x730), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x610), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x720));
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, 0x7002C), 0);
}

void LoadTransferScreenAndPrompt56b0(void *arg0) {
    LoadTransferScreenAssets(arg0, 1, 0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022056b0, const Copy2 *, 0x0), 0);
}

void LoadTransferScreenAndPrompt55d0(void *arg0) {
    LoadTransferScreenAssets(arg0, 0, 0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022055d0, const Copy2 *, 0x0), 0);
}

void LoadTransferScreenAndPrompt56a0(void *arg0) {
    LoadTransferScreenAssets(arg0, 1, 0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022056a0, const Copy2 *, 0x0), 0);
}

