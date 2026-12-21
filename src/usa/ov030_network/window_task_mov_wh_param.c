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
