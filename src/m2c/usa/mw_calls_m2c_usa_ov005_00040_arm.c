/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownTransferChannelAndSave ov005_021e3f34_usa_m2c
#define OpenTransferDialog2 ov005_021e49dc_usa_m2c
#define OpenTransferDialog1 ov005_021e49c4_usa_m2c
#define SetUpTransferModeControlsMode0 ov005_021e413c_usa_m2c
#define OpenTransferDialog0 ov005_021e49ac_usa_m2c
#define SetTransferPanelMode target_021e4b50
#define ReturnToPreviousScene target_020022b0
#define ShutDownMpSession target_0201db08
#define CommitSaveWithWorkerSync target_0202c25c
#define SetUpTransferModeControls target_021e3f78
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gMpMgr target_021a2b34
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ReturnToPreviousScene();
 ShutDownMpSession();
 CommitSaveWithWorkerSync();
 SetUpTransferModeControls();
 SetTransferPanelMode();
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveManagerHigh;
extern void *gMpMgr;

void ShutdownTransferChannelAndSave(void *arg0) {
    ShutDownMpSession(gMpMgr);
    ReturnToPreviousScene(M2C_FIELD(arg0, s32 *, 0x10));
    if (M2C_FIELD(&gSaveManagerHigh, u8 *, 0xB08) == 0) {
        return;
    }
    CommitSaveWithWorkerSync(&gSaveManager);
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

