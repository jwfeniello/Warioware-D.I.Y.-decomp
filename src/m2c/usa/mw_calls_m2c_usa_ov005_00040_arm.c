/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownTransferChannelAndSave ov005_021e3f34_usa_m2c
#define OpenTransferDialog2 ov005_021e49dc_usa_m2c
#define OpenTransferDialog1 ov005_021e49c4_usa_m2c
#define SetUpTransferModeControlsMode0 ov005_021e413c_usa_m2c
#define OpenTransferDialog0 ov005_021e49ac_usa_m2c
#define SetTransferPanelMode target_021e4b50
#define SetSceneDirtyFlag target_020022b0
#define DrainChannelAndReset target_0201db08
#define CommitSaveWithWorkerSync target_0202c25c
#define SetUpTransferModeControls target_021e3f78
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


 SetSceneDirtyFlag();
 DrainChannelAndReset();
 CommitSaveWithWorkerSync();
 SetUpTransferModeControls();
 SetTransferPanelMode();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern void *target_021a2b34;

void ShutdownTransferChannelAndSave(void *arg0) {
    DrainChannelAndReset(target_021a2b34);
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) == 0) {
        return;
    }
    CommitSaveWithWorkerSync(&target_021a2d24);
}

void OpenTransferDialog2(void *arg0, void *arg1) {
    SetTransferPanelMode(arg0, arg1, 2, 0x7001C);
}

void OpenTransferDialog1(void *arg0, void *arg1) {
    SetTransferPanelMode(arg0, arg1, 1, 0x7001B);
}

void SetUpTransferModeControlsMode0(void *arg0) {
    SetUpTransferModeControls(arg0, 0);
}

void OpenTransferDialog0(void *arg0, void *arg1) {
    SetTransferPanelMode(arg0, arg1, 0, 0x7001D);
}

