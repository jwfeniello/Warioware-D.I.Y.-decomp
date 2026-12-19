/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunWfcSettings ov005_02203614_usa_m2c_callsite_size_composed
#define gScreens target_020c94f4
#define gTouchInput target_020c97d8
#define gSound target_020ca010
#define OS_WaitVBlankIntr target_02094be8
#define GetTransferContext_020263b8 target_020263b8
#define GX_VBlankIntr target_0208fd10
#define EnableIrq target_02094b58
#define PM_SetLCDPower target_0209c234
#define EnableInterrupts_021ea1ec target_021ea1ec
#define ReturnToPreviousScene target_020022b0_a2
#define ApplyDisplaySettings target_02003e9c_a2
#define Call_InitSaveWorkerSession target_020263d8_a5
#define InitTransferConfig target_02020b98
#define DoNothing_0200283c target_0200283c
#define StartTouchSampling target_02005a70
#define StopTouchSampling target_02005ab4
#define InitSoundStreamHeapAndThread target_02005cb4
#define ShutdownSoundSystem_02005d5c target_02005d5c
#define GX_DispOn target_0208fd80
#define InitCenterTransferConfig target_021e0bbc
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef int s32;
typedef unsigned short u16;
s32 * GetTransferContext_020263b8();
extern s32 gTouchInput;
extern s32 gSound;
extern s32 target_020c88a0;
s32 GX_VBlankIntr();
s32 EnableIrq();
s32 OS_WaitVBlankIntr();
s32 PM_SetLCDPower();
u16 EnableInterrupts_021ea1ec();
void  ReturnToPreviousScene();
void  ApplyDisplaySettings();
void  Call_InitSaveWorkerSession();    /* RunWfcSetupUtility */
void * InitTransferConfig();
void DoNothing_0200283c();
void StartTouchSampling();
void StopTouchSampling();
void InitSoundStreamHeapAndThread();
void ShutdownSoundSystem_02005d5c();
void GX_DispOn();
void InitCenterTransferConfig();
#define MAIN_BRIGHTNESS 0xC            /* in gScreens, and the same for the sub screen */
#define SUB_BRIGHTNESS 0x134
#define REG_DISPCNT 0x04001000         /* the sub engine's display control */

/* Update of the scene of mode 8 ("You can change Nintendo WFC settings."):
 * stops touch and sound, runs the Wi-Fi setup utility of the DS, which takes
 * the whole system over, then starts everything again with a white screen and
 * returns to the Center. */
void RunWfcSettings(SceneBase *scene) {
    struct {
        TransferConfig config;
    } frame;
    s32 last;
    s32 *worker;

    worker = GetTransferContext_020263b8();
    StopTouchSampling(&gTouchInput);
    ShutdownSoundSystem_02005d5c(&gSound);
    OS_WaitVBlankIntr();
    DoNothing_0200283c(&target_020c88a0);
    InitTransferConfig(&frame.config);
    InitCenterTransferConfig(&frame.config);
    last = 0;
    Call_InitSaveWorkerSession(worker, (s32) &frame.config, 1, 0, last);
    GX_VBlankIntr(1);
    EnableInterrupts_021ea1ec();
    EnableIrq();
    StartTouchSampling(&gTouchInput);
    InitSoundStreamHeapAndThread(&gSound);
    *(s32 *) ((unsigned char *) gScreens + MAIN_BRIGHTNESS) = 0x10;
    *(s32 *) ((unsigned char *) gScreens + SUB_BRIGHTNESS) = 0x10;
    ApplyDisplaySettings((s32) gScreens, 0x10);
    do {
    } while (PM_SetLCDPower(1) == 0);
    OS_WaitVBlankIntr();
    GX_DispOn();
    *(s32 *)REG_DISPCNT |= 0x10000;
    ReturnToPreviousScene(scene->manager, REG_DISPCNT);
}
