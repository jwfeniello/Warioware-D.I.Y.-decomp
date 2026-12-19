/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define window_taskV ov030_0223e834_usa_m2c
#define DWCi_MOV_MBP_IsBootableAll ov030_0223f5a8_usa_m2c
#define window_dispCell ov030_0223ecd8_usa_m2c
#define DWCi_MOV_WH_StateOutSetParentWEPKey ov030_0223fe80_usa_m2c
#define window_taskEnd ov030_0223ee24_usa_m2c
#define MBPi_CheckAllReboot ov030_0223f71c_usa_m2c
#define window_taskEnd2 ov030_0223eef0_usa_m2c
#define DWCi_MOV_WH_StateOutSetParentParam ov030_0223fdb0_usa_m2c
#define DWCi_MOV_WH_StateInSetParentParam ov030_0223fd6c_usa_m2c
#define DWCi_MOV_WH_MemInit ov030_0223fc94_usa_m2c
#define DWCi_MOV_WH_SetError ov030_0223fd4c_usa_m2c
#define gDwcUtilWindow target_022557bc
#define gMovWh target_022557c4
#define DWCi_MOV_WH_ChangeSysState target_0223fcd0
#define gMovMbp target_022557c0
#define DWCi_TSKlChangeFunc target_02244c20
#define G2x_ChangeBlendBrightness_ target_02091460
#define DWCi_MOV_WH_StateInStartParent target_0223feb8
#define window_taskMove target_0223e894
#define MB_CommIsBootable target_020a0bb0
#define DWCi_CELLlGetObjNum target_02242414
#define DWCi_CELLlGetPosition target_02242690
#define DWCi_CELLlSetEffect target_0224241c
#define window_taskEnd1 target_0223ee60
#define MB_EndToIdle target_020a4de4
#define window_taskEnd3 target_0223ef4c
#define DWCi_MOV_WH_StateInSetParentWEPKey target_0223fe1c
#define WM_SetParentParameter target_0209f090
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWCi_MOV_WH_SetError_ target_0223fd4c
#define DWCi_MOV_WH_StateOutSetParentParam_ target_0223fdb0
void DWCi_MOV_WH_SetError_(int error);
void DWCi_MOV_WH_StateOutSetParentParam_(void *arg);

/* Darkens the screen behind the dialog, then lets the box move in. */
void window_taskV(UtilTask *task, void *arg)
{
    gDwcUtilWindow->brightness--;
    G2x_ChangeBlendBrightness_(REG_BLEND_MAIN, gDwcUtilWindow->brightness);
    if (gDwcUtilWindow->brightness > -12) {
        return;
    }
    DWCi_TSKlChangeFunc(task, window_taskMove);
}

/* Whether every child that is connected has the whole program. */
int DWCi_MOV_MBP_IsBootableAll(void)
{
    u16 aid;

    if (gMovMbp->state.connected == 0) {
        return 0;
    }
    for (aid = 1; aid < 16; aid++) {
        if ((gMovMbp->state.connected & (1 << aid)) && MB_CommIsBootable(aid) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Hides the sprites of a cell that are above line `y` (or off the screen), so
 * that the box seems to come out from there. */
void window_dispCell(UtilCell *cell, int y)
{
    int spriteX;
    int spriteY;
    int count;
    int effect;
    int i;

    count = DWCi_CELLlGetObjNum(cell);
    for (i = 0; i < count; i++) {
        DWCi_CELLlGetPosition(cell, i, &spriteX, &spriteY);
        if (spriteY >= y && spriteY < 192) {
            effect = 0;
        } else {
            effect = 0x200;
        }
        DWCi_CELLlSetEffect(cell, i, effect, 0);
    }
}

void DWCi_MOV_WH_StateOutSetParentWEPKey(void *arg)
{
    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError_(((WmResult *)arg)->errcode);
        DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
        return;
    }
    if (!DWCi_MOV_WH_StateInStartParent()) {
        DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
    }
}

/* Waits eight frames before the dialog closes. */
void window_taskEnd(UtilTask *task, void *arg)
{
    gDwcUtilWindow->frames++;
    if (gDwcUtilWindow->frames < 8) {
        return;
    }
    DWCi_TSKlChangeFunc(task, window_taskEnd1);
}

/* Ends the Download Play parent when all connected children have restarted. */
void MBPi_CheckAllReboot(void)
{
    if (gMovMbp->state.state == MOV_MBP_STATE_REBOOTING && gMovMbp->state.connected == gMovMbp->state.rebooting) {
        MB_EndToIdle();
    }
}

/* Lights the screen behind the dialog up again. */
void window_taskEnd2(UtilTask *task, void *arg)
{
    gDwcUtilWindow->brightness++;
    G2x_ChangeBlendBrightness_(REG_BLEND_MAIN, gDwcUtilWindow->brightness);
    if (gDwcUtilWindow->brightness < 0) {
        return;
    }
    DWCi_TSKlChangeFunc(task, window_taskEnd3);
}

/* The parent's parameters are set: next the WEP key, if there is one, then
 * the start. */
void DWCi_MOV_WH_StateOutSetParentParam(void *arg)
{
    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError_(((WmResult *)arg)->errcode);
        DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
        return;
    }
    if (gMovWh.work->wepKeySetup != 0) {
        if (!DWCi_MOV_WH_StateInSetParentWEPKey()) {
            DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
        }
        return;
    }
    if (!DWCi_MOV_WH_StateInStartParent()) {
        DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
    }
}

int DWCi_MOV_WH_StateInSetParentParam(void)
{
    int error;

    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    error = WM_SetParentParameter(DWCi_MOV_WH_StateOutSetParentParam_, gMovWh.work);
    if (error == WM_ERRCODE_OPERATING) {
        return 1;
    }
    DWCi_MOV_WH_SetError_(error);
    DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
    return 0;
}

/* Takes the wireless link's work, with the state MOV_WH_STOP. */
void DWCi_MOV_WH_MemInit(void *work)
{
    gMovWh.work = work;
    ((MovWhWork *)work)->state = MOV_WH_STOP;
    gMovWh.work->unknown13a8 = 0;
    gMovWh.work->wepKeySetup = 0;
    gMovWh.work->unknown13b0 = 0;
}

/* Remembers an error, unless one was reported before. */
void DWCi_MOV_WH_SetError(int error)
{
    if (gMovWh.work->state - MOV_WH_ERROR > 1U) {
        gMovWh.work->lastError = error;
    }
}
