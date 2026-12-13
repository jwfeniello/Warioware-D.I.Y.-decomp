/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnChannelEventState1A main_0201ffa0_usa_m2c
#define Wireless_HandleChannelStateEvent main_0201fc24_usa_m2c
#define Wireless_OnChannelEventState5D main_02020648_usa_m2c
#define OnChannelEventState1C main_020200cc_usa_m2c
#define OnChannelEventState5A main_020202fc_usa_m2c
#define Wireless_CompleteChannelRequestWithCopy main_0201fdf4_usa_m2c
#define OnChannelEventState5D main_02020664_usa_m2c
#define Wireless_OnChannelEventState1B main_0201ffd8_usa_m2c
#define Wireless_HandleConnectEvent main_02020334_usa_m2c
#define Wireless_HandleLinkEvent main_0201fea0_usa_m2c
#define Wireless_UpdateChannelEventState main_0202069c_usa_m2c
#define OnChannelEventState1B main_0201fff4_usa_m2c
#define Wireless_HandleChannelStateEventB main_0202002c_usa_m2c
#define Wireless_HandleChannelEvent main_0201fc64_usa_m2c
#define Wireless_OnChannelEventState1C main_020200b0_usa_m2c
#define OnChannelEventState5B main_020205bc_usa_m2c
#define Wireless_OnChannelEventState5B main_020205a0_usa_m2c
#define Wireless_HandleScanResult main_02020104_usa_m2c
#define Wireless_OnChannelEventState5C main_020205f4_usa_m2c
#define HandleChannelStateEvent main_0201fc40_usa_m2c
#define Wireless_OnChannelEventState5A main_020202e0_usa_m2c
#define Wireless_HandleDisconnectEvent main_020204d8_usa_m2c
#define Wireless_HandleChannelReplyFlags main_0201ff44_usa_m2c
#define OnChannelEventState5C main_02020610_usa_m2c
#define Wireless_OnChannelEventState1A main_0201ff84_usa_m2c
#define Wireless_OnChannelStepResult main_0201fbd4_usa_m2c
#define gMpMgr target_021a2b34
#define RaiseMpError target_0201ef74
#define CompleteMpStep target_0201eef0
#define FailMpStep target_0201ef1c
#define OnChannelStepResult target_0201fbf0
#define HandleMeasureChannelResult target_0201fc80
#define HandlePortSendResult target_0201fe10
#define HandlePortRecvEvent target_0201febc
#define HandleSetGameInfoResult target_0201ff60
#define HandleChannelStateEvent_02020048 target_02020048
#define HandleScanResult target_02020120
#define HandleConnectEvent target_02020350
#define HandleChildStartMPEvent target_020204f4
#define HandleStartParentEvent target_020206b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CompleteMpStep();
 FailMpStep();
 RaiseMpError();
 OnChannelStepResult();
 target_0201fc40();
 HandleMeasureChannelResult();
 HandlePortSendResult();
 HandlePortRecvEvent();
 HandleSetGameInfoResult();
 target_0201ffa0();
 target_0201fff4();
 HandleChannelStateEvent_02020048();
 target_020200cc();
 HandleScanResult();
 target_020202fc();
 HandleConnectEvent();
 HandleChildStartMPEvent();
 target_020205bc();
 target_02020610();
 target_02020664();
 HandleStartParentEvent();
extern void *gMpMgr;

void OnChannelEventState1A(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RaiseMpError(arg0, 1);
        FailMpStep(arg0, 0xB);
        return;
    }
    CompleteMpStep(arg0, 0xB);
}

void Wireless_HandleChannelStateEvent(void *arg0) {
    target_0201fc40(gMpMgr, arg0);
}

void Wireless_OnChannelEventState5D(void *arg0) {
    target_02020664(gMpMgr, arg0);
}

void OnChannelEventState1C(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RaiseMpError(arg0, 1);
        FailMpStep(arg0, 0xB);
        return;
    }
    CompleteMpStep(arg0, 0xB);
}

void OnChannelEventState5A(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RaiseMpError(arg0, 5);
        FailMpStep(arg0, 0xB);
        return;
    }
    CompleteMpStep(arg0, 0xB);
}

void Wireless_CompleteChannelRequestWithCopy(void *arg0) {
    HandlePortSendResult(gMpMgr, arg0);
}

void OnChannelEventState5D(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RaiseMpError(arg0, 5);
        FailMpStep(arg0, 0xB);
        return;
    }
    CompleteMpStep(arg0, 0xB);
}

void Wireless_OnChannelEventState1B(void *arg0) {
    target_0201fff4(gMpMgr, arg0);
}

void Wireless_HandleConnectEvent(void *arg0) {
    HandleConnectEvent(gMpMgr, arg0);
}

void Wireless_HandleLinkEvent(void *arg0) {
    HandlePortRecvEvent(gMpMgr, arg0);
}

void Wireless_UpdateChannelEventState(M2C_UNK arg0) {
    HandleStartParentEvent(gMpMgr, arg0);
}

void OnChannelEventState1B(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RaiseMpError(arg0, 1);
        FailMpStep(arg0, 0xB);
        return;
    }
    CompleteMpStep(arg0, 0xB);
}

void Wireless_HandleChannelStateEventB(void *arg0) {
    HandleChannelStateEvent_02020048(gMpMgr, arg0);
}

void Wireless_HandleChannelEvent(void *arg0) {
    HandleMeasureChannelResult(gMpMgr, arg0);
}

void Wireless_OnChannelEventState1C(void *arg0) {
    target_020200cc(gMpMgr, arg0);
}

void OnChannelEventState5B(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RaiseMpError(arg0, 5);
        FailMpStep(arg0, 0xB);
        return;
    }
    CompleteMpStep(arg0, 0xB);
}

void Wireless_OnChannelEventState5B(void *arg0) {
    target_020205bc(gMpMgr, arg0);
}

void Wireless_HandleScanResult(void *arg0) {
    HandleScanResult(gMpMgr, arg0);
}

void Wireless_OnChannelEventState5C(void *arg0) {
    target_02020610(gMpMgr, arg0);
}

void HandleChannelStateEvent(void *arg0, void *arg1) {
    u16 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u16 *, 2);
    switch (temp_r1) {
    case 0:
        return;
    case 8:
        RaiseMpError(arg0, 1);
        return;
    }
}

void Wireless_OnChannelEventState5A(void *arg0) {
    target_020202fc(gMpMgr, arg0);
}

void Wireless_HandleDisconnectEvent(void *arg0) {
    HandleChildStartMPEvent(gMpMgr, arg0);
}

void Wireless_HandleChannelReplyFlags(void *arg0) {
    HandleSetGameInfoResult(gMpMgr, arg0);
}

void OnChannelEventState5C(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RaiseMpError(arg0, 5);
        FailMpStep(arg0, 0xB);
        return;
    }
    CompleteMpStep(arg0, 0xB);
}

void Wireless_OnChannelEventState1A(void *arg0) {
    target_0201ffa0(gMpMgr, arg0);
}

void Wireless_OnChannelStepResult(void *arg0) {
    OnChannelStepResult(gMpMgr, arg0);
}

