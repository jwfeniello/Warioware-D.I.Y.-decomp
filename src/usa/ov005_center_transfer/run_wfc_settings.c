#include "wwdiy/center_exchange.h"
typedef int s32;
typedef unsigned short u16;
s32 * GetTransferHolder();
extern s32 gTouchInput;
extern s32 gSound;
extern s32 gMainHeap;
s32 GX_VBlankIntr();
s32 OS_EnableInterrupts();
s32 OS_WaitVBlankIntr();
s32 PM_SetLCDPower();
u16 EnableInterrupts_021ea1ec();
void  ReturnToPreviousScene();
void  ApplyDisplaySettings();
void  Transfer_RunWfcSetup();    /* RunWfcSetupUtility */
void * InitTransferConfig();
void CheckMainHeap();
void StartTouchSampling();
void StopTouchSampling();
void InitSoundStreamHeapAndThread();
void ShutdownSound();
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

    worker = GetTransferHolder();
    StopTouchSampling(&gTouchInput);
    ShutdownSound(&gSound);
    OS_WaitVBlankIntr();
    CheckMainHeap(&gMainHeap);
    InitTransferConfig(&frame.config);
    InitCenterTransferConfig(&frame.config);
    last = 0;
    Transfer_RunWfcSetup(worker, (s32) &frame.config, 1, 0, last);
    GX_VBlankIntr(1);
    EnableInterrupts_021ea1ec();
    OS_EnableInterrupts();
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
