/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAnim5128 ov005_021f6970_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnimG ov005_021f6c98_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferRecordScreen ov005_021f6d9c_usa_m2c_objects_sweep_sp2p4_args
#define EnableTransferSlot8 ov005_021f8098_usa_m2c_objects_sweep_sp2p4_args
#define EnableTransferSlot10 ov005_021f8138_usa_m2c_objects_sweep_sp2p4_args
#define EnableTransferSlot9 ov005_021f81e4_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferSlotEnabled target_0220185c
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPanelCallback target_021fbcd8
#define HideTransferPromptAndRestart target_021fbd50
#define StartTransferPromptAnimation target_02202800
#define LoadTransferScreenAssets target_021ef884
#define UpdateTransferRecordBuffers target_021f00d8
#define LoadTransferRecordData target_02202a90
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
M2C_UNK UpdateTransferRecordBuffers();
M2C_UNK ShowTransferModePanelLayout();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK StartTransferPromptAnimation();
M2C_UNK LoadTransferRecordData();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_022050c8;
extern M2C_UNK target_02205128;
extern M2C_UNK target_02205440;
extern M2C_UNK target_02205448;
extern M2C_UNK target_022054e8;
extern M2C_UNK target_022054f8;

void StartTransferPromptAnim5128(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205128, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void StartTransferPromptAnimG(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022054f8, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ShowTransferRecordScreen(M2C_UNK arg0) {
    LoadTransferRecordData(arg0, 0, 1);
    UpdateTransferRecordBuffers(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022054e8, const Copy2 *, 0x0), 0);
    LoadTransferScreenAssets(arg0, 1, 0);
}

void EnableTransferSlot8(void *arg0) {
    ShowTransferModePanelLayout(arg0, 0xA);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 1, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_022050c8, const Copy2 *, 0x0), 1);
}

void EnableTransferSlot10(void *arg0) {
    ShowTransferModePanelLayout(arg0, 0xA);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 1, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205448, const Copy2 *, 0x0), 1);
}

void EnableTransferSlot9(void *arg0) {
    ShowTransferModePanelLayout(arg0, 7);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 1, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205440, const Copy2 *, 0x0), 1);
}

