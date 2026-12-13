/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTransferDeviceAndDisplay ov005_02203614_usa_m2c_callsite_size_composed
#define gScreens target_020c94f4
#define gTouchInput target_020c97d8
#define OS_WaitVBlankIntr target_02094be8
#define GetTransferContext_020263b8 target_020263b8
#define GX_VBlankIntr target_0208fd10
#define EnableIrq target_02094b58
#define PM_SetLCDPower target_0209c234
#define EnableInterrupts_021ea1ec target_021ea1ec
#define ReturnToPreviousScene target_020022b0_a2
#define ApplyDisplaySettings target_02003e9c_a2
#define Call_InitSaveWorkerSession target_020263d8_a5
#define InitWideStringNameEntry target_02020b98
#define DoNothing_0200283c target_0200283c
#define InitDeviceOnce target_02005a70
#define StopCameraIfActive target_02005ab4
#define InitSoundStreamHeapAndThread target_02005cb4
#define ShutdownSoundSystem_02005d5c target_02005d5c
#define GX_DispOn target_0208fd80
#define InitializeUoreSettings target_021e0bbc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK * GetTransferContext_020263b8();
extern M2C_UNK gScreens;
extern M2C_UNK gTouchInput;
extern M2C_UNK target_020ca010;
extern s32 target_020c88a0;
s32 GX_VBlankIntr();
s32 EnableIrq();
s32 OS_WaitVBlankIntr();
s32 PM_SetLCDPower();
u16 EnableInterrupts_021ea1ec();
void  ReturnToPreviousScene();
void  ApplyDisplaySettings();
void  Call_InitSaveWorkerSession();
void * InitWideStringNameEntry();
void DoNothing_0200283c();
void InitDeviceOnce();
void StopCameraIfActive();
void InitSoundStreamHeapAndThread();
void ShutdownSoundSystem_02005d5c();
void GX_DispOn();
void InitializeUoreSettings();

void InitTransferDeviceAndDisplay(void *arg0) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[108];
    } frame;
    s32 outgoing_0;

    s32 *temp_r4;

    temp_r4 = GetTransferContext_020263b8();
    StopCameraIfActive(&gTouchInput);
    ShutdownSoundSystem_02005d5c(&target_020ca010);
    OS_WaitVBlankIntr();
    DoNothing_0200283c(&target_020c88a0);
    InitWideStringNameEntry(&frame.sp4);
    InitializeUoreSettings(&frame.sp4);
    outgoing_0 = 0;
    Call_InitSaveWorkerSession(temp_r4, (s32) &frame.sp4, 1, 0, outgoing_0);
    GX_VBlankIntr(1);
    EnableInterrupts_021ea1ec();
    EnableIrq();
    InitDeviceOnce(&gTouchInput);
    InitSoundStreamHeapAndThread(&target_020ca010);
    M2C_FIELD(&gScreens, s32 *, 0xC) = 0x10;
    M2C_FIELD(&gScreens, s32 *, 0x134) = 0x10;
    ApplyDisplaySettings((s32) &gScreens, 0x10);
    do {

    } while (PM_SetLCDPower(1) == 0);
    OS_WaitVBlankIntr();
    GX_DispOn();
    *(s32 *)0x04001000 |= 0x10000;
    ReturnToPreviousScene(M2C_FIELD(arg0, void **, 0x10), 0x04001000);
}

