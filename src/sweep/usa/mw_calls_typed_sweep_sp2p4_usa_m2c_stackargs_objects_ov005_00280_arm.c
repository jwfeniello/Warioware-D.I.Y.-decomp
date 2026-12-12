/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferOptionMessage_Flag0 ov005_021ebad8_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferOptionMessage_Flag1 ov005_021ebb3c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetupTransferModePanelText ov005_021ebd38_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define GetMessageString target_0200c3cc
#define SetTransferDialogText target_021fc71c
#define RefreshTransferPanelEntrySprites target_02201b00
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
extern M2C_UNK target_02205a70;
extern s32 target_021a2760;
extern s32 target_021a2bd8;
s8 * GetMessageString();
void SetTransferDialogText();
void RefreshTransferPanelEntrySprites();

void ShowTransferOptionMessage_Flag0(void *arg0, s32 arg1) {
    s32 var_r1;

    target_021a2bd8 = 0;
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205a70, const Copy2 *, 0x0));
    if (target_021a2bd8 == 0) {
        var_r1 = 0x70002;
    } else {
        var_r1 = 0x70003;
    }
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, var_r1), 0);
}

void ShowTransferOptionMessage_Flag1(void *arg0, s32 arg1) {
    s32 var_r1;

    target_021a2bd8 = 1;
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205a70, const Copy2 *, 0x0));
    if (target_021a2bd8 == 0) {
        var_r1 = 0x70002;
    } else {
        var_r1 = 0x70003;
    }
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, var_r1), 0);
}

void SetupTransferModePanelText(void *arg0, s32 arg1) {
    s32 var_r1;

    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205a70, const Copy2 *, 0x0));
    if (target_021a2bd8 == 0) {
        var_r1 = 0x70002;
    } else {
        var_r1 = 0x70003;
    }
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, var_r1), 0);
}

