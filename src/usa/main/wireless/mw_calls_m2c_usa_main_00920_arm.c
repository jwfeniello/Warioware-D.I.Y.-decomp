/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEnableResult main_0201ffa0_usa_m2c
#define Wireless_OnIndication main_0201fc24_usa_m2c
#define Wireless_OnSetParentParameter main_02020648_usa_m2c
#define HandlePowerOffResult main_020200cc_usa_m2c
#define HandleEndScanResult main_020202fc_usa_m2c
#define Wireless_OnPortSend main_0201fdf4_usa_m2c
#define HandleSetParentParameterResult main_02020664_usa_m2c
#define Wireless_OnDisable main_0201ffd8_usa_m2c
#define Wireless_OnConnect main_02020334_usa_m2c
#define Wireless_OnPortRecv main_0201fea0_usa_m2c
#define Wireless_OnStartParent main_0202069c_usa_m2c
#define HandleDisableResult main_0201fff4_usa_m2c
#define Wireless_OnPowerOn main_0202002c_usa_m2c
#define Wireless_OnMeasureChannel main_0201fc64_usa_m2c
#define Wireless_OnPowerOff main_020200b0_usa_m2c
#define HandleChildEndMpResult main_020205bc_usa_m2c
#define Wireless_OnChildEndMp main_020205a0_usa_m2c
#define Wireless_OnScan main_02020104_usa_m2c
#define Wireless_OnDisconnect main_020205f4_usa_m2c
#define HandleWmIndication main_0201fc40_usa_m2c
#define Wireless_OnEndScan main_020202e0_usa_m2c
#define Wireless_OnChildStartMp main_020204d8_usa_m2c
#define Wireless_OnSetGameInfo main_0201ff44_usa_m2c
#define HandleDisconnectResult main_02020610_usa_m2c
#define Wireless_OnEnable main_0201ff84_usa_m2c
#define Wireless_OnReset main_0201fbd4_usa_m2c
#define gMpMgr target_021a2b34
#define RaiseMpError target_0201ef74
#define FailMpStep target_0201ef1c
#define CompleteMpStep target_0201eef0
#define HandleResetResult target_0201fbf0
#define HandleMeasureChannelResult target_0201fc80
#define HandlePortSendResult target_0201fe10
#define HandlePortRecvEvent target_0201febc
#define HandleSetGameInfoResult target_0201ff60
#define HandlePowerOnResult target_02020048
#define HandleScanResult target_02020120
#define HandleConnectEvent target_02020350
#define HandleChildStartMPEvent target_020204f4
#define HandleStartParentEvent target_020206b8
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* The callbacks WM calls when a step of the session ends (see
 * wwdiy/multiplayer_calls.h). Each comes in two parts: a Wireless_...
 * function, which WM calls with the result, and the handler, which gets the
 * session as well. The handlers without a longer job only report success or
 * failure. WM_ERRCODE_FIFO_ERROR is the only one of WM's own indications
 * that matters. */
#define WM_ERRCODE_SUCCESS 0
#define WM_ERRCODE_FIFO_ERROR 8

/* Handlers of this file, as the Wireless_... functions call them. */
void target_0201fc40(MpMgr *session, const MpWmResult *result); /* HandleWmIndication */
void target_0201ffa0(MpMgr *session, const MpWmResult *result); /* HandleEnableResult */
void target_0201fff4(MpMgr *session, const MpWmResult *result); /* HandleDisableResult */
void target_020200cc(MpMgr *session, const MpWmResult *result); /* HandlePowerOffResult */
void target_020202fc(MpMgr *session, const MpWmResult *result); /* HandleEndScanResult */
void target_020205bc(MpMgr *session, const MpWmResult *result); /* HandleChildEndMpResult */
void target_02020610(MpMgr *session, const MpWmResult *result); /* HandleDisconnectResult */
void target_02020664(MpMgr *session, const MpWmResult *result); /* HandleSetParentParameterResult */
/* Handlers of other files. */
void HandleResetResult(MpMgr *session, const MpWmResult *result);
void HandleMeasureChannelResult(MpMgr *session, const MpWmResult *result);
void HandlePortSendResult(MpMgr *session, const MpWmResult *result);
void HandlePortRecvEvent(MpMgr *session, const MpWmResult *result);
void HandleSetGameInfoResult(MpMgr *session, const MpWmResult *result);
void HandlePowerOnResult(MpMgr *session, const MpWmResult *result);
void HandleScanResult(MpMgr *session, const MpWmResult *result);
void HandleConnectEvent(MpMgr *session, const MpWmResult *result);
void HandleChildStartMPEvent(MpMgr *session, const MpWmResult *result);
void HandleStartParentEvent(MpMgr *session, const MpWmResult *result);

/* WM was enabled (INITIALIZED to ENABLED). */
void HandleEnableResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        RaiseMpError(session, MP_ERROR_FATAL);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* WM callback: an indication of WM's own, not the answer to a call. */
void Wireless_OnIndication(const MpWmResult *result)
{
    target_0201fc40(gMpMgr, result);
}

/* WM callback: the parent parameters were set. */
void Wireless_OnSetParentParameter(const MpWmResult *result)
{
    target_02020664(gMpMgr, result);
}

/* The wireless hardware was switched off (IDLE to ENABLED). */
void HandlePowerOffResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        RaiseMpError(session, MP_ERROR_FATAL);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* The search for parents has ended (SCANNING to IDLE). */
void HandleEndScanResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* WM callback: a packet was sent. */
void Wireless_OnPortSend(const MpWmResult *result)
{
    HandlePortSendResult(gMpMgr, result);
}

/* The parent parameters were set (CHANNEL_CHOSEN to PARENT_READY). */
void HandleSetParentParameterResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* WM callback: WM was disabled. */
void Wireless_OnDisable(const MpWmResult *result)
{
    target_0201fff4(gMpMgr, result);
}

/* WM callback: the child's connection to a parent. */
void Wireless_OnConnect(const MpWmResult *result)
{
    HandleConnectEvent(gMpMgr, result);
}

/* WM callback: a packet has arrived on the port of the session. */
void Wireless_OnPortRecv(const MpWmResult *result)
{
    HandlePortRecvEvent(gMpMgr, result);
}

/* WM callback: the parent has started, or a child came or went. */
void Wireless_OnStartParent(const MpWmResult *result)
{
    HandleStartParentEvent(gMpMgr, result);
}

/* WM was disabled (ENABLED to INITIALIZED). */
void HandleDisableResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        RaiseMpError(session, MP_ERROR_FATAL);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* WM callback: the wireless hardware was switched on. */
void Wireless_OnPowerOn(const MpWmResult *result)
{
    HandlePowerOnResult(gMpMgr, result);
}

/* WM callback: a channel was measured. */
void Wireless_OnMeasureChannel(const MpWmResult *result)
{
    HandleMeasureChannelResult(gMpMgr, result);
}

/* WM callback: the wireless hardware was switched off. */
void Wireless_OnPowerOff(const MpWmResult *result)
{
    target_020200cc(gMpMgr, result);
}

/* The child has stopped exchanging data (CHILD_MP to CHILD_CONNECTED). */
void HandleChildEndMpResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* WM callback: the child has stopped exchanging data. */
void Wireless_OnChildEndMp(const MpWmResult *result)
{
    target_020205bc(gMpMgr, result);
}

/* WM callback: a scan has found a parent, or nothing. */
void Wireless_OnScan(const MpWmResult *result)
{
    HandleScanResult(gMpMgr, result);
}

/* WM callback: the child has left its parent. */
void Wireless_OnDisconnect(const MpWmResult *result)
{
    target_02020610(gMpMgr, result);
}

/* An indication of WM's own: only a broken connection to the other
 * processor is an error, and a fatal one. */
void HandleWmIndication(MpMgr *session, const MpWmResult *result)
{
    switch (result->errcode) {
    case WM_ERRCODE_SUCCESS:
        return;
    case WM_ERRCODE_FIFO_ERROR:
        RaiseMpError(session, MP_ERROR_FATAL);
        return;
    }
}

/* WM callback: the search for parents has ended. */
void Wireless_OnEndScan(const MpWmResult *result)
{
    target_020202fc(gMpMgr, result);
}

/* WM callback: data exchange on the child. */
void Wireless_OnChildStartMp(const MpWmResult *result)
{
    HandleChildStartMPEvent(gMpMgr, result);
}

/* WM callback: the parent's game info was set. */
void Wireless_OnSetGameInfo(const MpWmResult *result)
{
    HandleSetGameInfoResult(gMpMgr, result);
}

/* The child has left its parent (CHILD_CONNECTED to IDLE). */
void HandleDisconnectResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* WM callback: WM was enabled. */
void Wireless_OnEnable(const MpWmResult *result)
{
    target_0201ffa0(gMpMgr, result);
}

/* WM callback: the reset after an error has ended. */
void Wireless_OnReset(const MpWmResult *result)
{
    HandleResetResult(gMpMgr, result);
}
