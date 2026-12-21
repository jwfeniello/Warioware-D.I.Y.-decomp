#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWCi_MOV_WH_IndicateHandler_ target_022409a8
#define DWCi_MOV_WH_StateOutEnd_ target_02240500
#define DWCi_MOV_WH_StateOutInitialize_ target_02240a14
void DWCi_MOV_WH_IndicateHandler_(void *arg);
void DWCi_MOV_WH_StateOutEnd_(void *arg);
void DWCi_MOV_WH_StateOutInitialize_(void *arg);

/* The wireless link's callbacks and steps: StateIn... asks the wireless
 * manager for the next step and returns 1 if it was accepted, StateOut... is
 * called when the step is over. */
void DWCi_MOV_WH_StateOutEndParent(void *arg)
{
    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(((WmResult *)arg)->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_IDLE);
}

void DWCi_MOV_WH_SetGgid(u32 ggid)
{
    gMovWh.work->ggid = ggid;
}

int DWCi_MOV_WH_GetSystemState(void)
{
    return gMovWh.work->state;
}

void DWCi_MOV_WH_StateOutEndChild(void *arg)
{
    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(((WmResult *)arg)->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_IDLE);
}

void DWCi_MOV_WH_StateOutEnd(void *arg)
{
    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_ChangeSysState(MOV_WH_FATAL);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_STOP);
}

/* The connected machines, one bit each. */
int DWCi_MOV_WH_GetBitmap(void)
{
    return gMovWh.work->bitmap;
}

int DWCi_MOV_WH_StateInStartParentKeyShare(void)
{
    int error;

    DWCi_MOV_WH_ChangeSysState(MOV_WH_KEYSHARING);
    error = WM_StartKeySharing(gMovWh.work->keySharing, 13);
    if (error == WM_ERRCODE_OPERATING) {
        return 1;
    }
    DWCi_MOV_WH_SetError(error);
    return 0;
}

int DWCi_MOV_WH_StateInStartParent(void)
{
    int error;

    if (gMovWh.work->state - MOV_WH_CONNECTED <= 2U) {
        return 1;
    }
    error = WM_StartParent(DWCi_MOV_WH_StateOutStartParent);
    if (error != WM_ERRCODE_OPERATING) {
        DWCi_MOV_WH_SetError(error);
        return 0;
    }
    gMovWh.work->aid = 0;
    gMovWh.work->bitmap = 1;
    return 1;
}

void DWCi_MOV_WH_StateOutReset(void *arg)
{
    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
        DWCi_MOV_WH_SetError(((WmResult *)arg)->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_IDLE);
}

int DWCi_MOV_WH_StateInEndParentKeyShare(void)
{
    int error;

    error = WM_EndKeySharing(gMovWh.work->keySharing);
    if (error == WM_ERRCODE_OPERATING) {
        return 1;
    }
    DWCi_MOV_WH_SetError(error);
    return 0;
}

void DWCi_MOV_WH_StateOutEndChildMP(void *arg)
{
    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(((WmResult *)arg)->errcode);
        DWCi_MOV_WH_Finalize();
        return;
    }
    if (!DWCi_MOV_WH_StateInEndChild()) {
        DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
    }
}

/* Measures how busy a radio channel is, for 30 milliseconds. */
int WHi_MeasureChannel(WmCallback callback, u16 channel)
{
    return WM_MeasureChannel(callback, 3, 17, channel, 30);
}

int DWCi_MOV_WH_StateInInitialize(void)
{
    int error;

    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    error = WM_Initialize(gMovWh.work->wmBuffer, DWCi_MOV_WH_StateOutInitialize_, 2);
    if (error == WM_ERRCODE_OPERATING) {
        return 1;
    }
    DWCi_MOV_WH_SetError(error);
    DWCi_MOV_WH_ChangeSysState(MOV_WH_FATAL);
    return 0;
}

/* Called for the wireless manager's own troubles; 8 stops the DS. */
void DWCi_MOV_WH_IndicateHandler(void *arg)
{
    if (((WmResult *)arg)->errcode != 8) {
        return;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
    OS_Terminate();
}

/* Sets the function that decides whether a child may connect. */
void DWCi_MOV_WH_SetJudgeAcceptFunc(void *judge)
{
    gMovWh.work->judgeAccept = judge;
}

void DWCi_MOV_WH_Reset(void)
{
    if (!DWCi_MOV_WH_StateInReset()) {
        DWCi_MOV_WH_ChangeSysState(MOV_WH_FATAL);
    }
}

/* Ends the wireless manager; the link has to be idle. */
int DWCi_MOV_WH_End(void)
{
    if (gMovWh.work->state != MOV_WH_IDLE) {
        OS_Terminate();
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    if (WM_End(DWCi_MOV_WH_StateOutEnd_) == WM_ERRCODE_OPERATING) {
        return 1;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
    return 0;
}

/* What machine `aid` shares with the others. */
void *DWCi_MOV_WH_GetSharedDataAdr(int aid)
{
    return WM_GetSharedDataAddress(gMovWh.work->dataSharing, gMovWh.work->dataSet, aid);
}

void DWCi_MOV_WH_StateOutInitialize(void *arg)
{
    int error;

    if (((WmResult *)arg)->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(((WmResult *)arg)->errcode);
        DWCi_MOV_WH_ChangeSysState(MOV_WH_FATAL);
        return;
    }
    error = WM_SetIndCallback(DWCi_MOV_WH_IndicateHandler_);
    if (error != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(error);
        DWCi_MOV_WH_ChangeSysState(MOV_WH_FATAL);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(MOV_WH_IDLE);
}
