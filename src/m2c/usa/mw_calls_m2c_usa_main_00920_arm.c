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
#define RequestChannelState target_0201ef74
#define FlagChannelEventMatch target_0201eef0
#define FlagChannelEventPending target_0201ef1c
#define OnChannelStepResult target_0201fbf0
#define HandleChannelEvent target_0201fc80
#define CompleteChannelRequestWithCopy target_0201fe10
#define HandleLinkEvent target_0201febc
#define HandleChannelReplyFlags target_0201ff60
#define HandleChannelStateEvent_02020048 target_02020048
#define HandleScanResult target_02020120
#define HandleConnectEvent target_02020350
#define HandleDisconnectEvent target_020204f4
#define UpdateWirelessChannelEventState target_020206b8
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


 FlagChannelEventMatch();
 FlagChannelEventPending();
 RequestChannelState();
 OnChannelStepResult();
 target_0201fc40();
 HandleChannelEvent();
 CompleteChannelRequestWithCopy();
 HandleLinkEvent();
 HandleChannelReplyFlags();
 target_0201ffa0();
 target_0201fff4();
 HandleChannelStateEvent_02020048();
 target_020200cc();
 HandleScanResult();
 target_020202fc();
 HandleConnectEvent();
 HandleDisconnectEvent();
 target_020205bc();
 target_02020610();
 target_02020664();
 UpdateWirelessChannelEventState();
extern void *target_021a2b34;

void OnChannelEventState1A(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 1);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void Wireless_HandleChannelStateEvent(void *arg0) {
    target_0201fc40(target_021a2b34, arg0);
}

void Wireless_OnChannelEventState5D(void *arg0) {
    target_02020664(target_021a2b34, arg0);
}

void OnChannelEventState1C(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 1);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void OnChannelEventState5A(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void Wireless_CompleteChannelRequestWithCopy(void *arg0) {
    CompleteChannelRequestWithCopy(target_021a2b34, arg0);
}

void OnChannelEventState5D(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void Wireless_OnChannelEventState1B(void *arg0) {
    target_0201fff4(target_021a2b34, arg0);
}

void Wireless_HandleConnectEvent(void *arg0) {
    HandleConnectEvent(target_021a2b34, arg0);
}

void Wireless_HandleLinkEvent(void *arg0) {
    HandleLinkEvent(target_021a2b34, arg0);
}

void Wireless_UpdateChannelEventState(M2C_UNK arg0) {
    UpdateWirelessChannelEventState(target_021a2b34, arg0);
}

void OnChannelEventState1B(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 1);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void Wireless_HandleChannelStateEventB(void *arg0) {
    HandleChannelStateEvent_02020048(target_021a2b34, arg0);
}

void Wireless_HandleChannelEvent(void *arg0) {
    HandleChannelEvent(target_021a2b34, arg0);
}

void Wireless_OnChannelEventState1C(void *arg0) {
    target_020200cc(target_021a2b34, arg0);
}

void OnChannelEventState5B(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void Wireless_OnChannelEventState5B(void *arg0) {
    target_020205bc(target_021a2b34, arg0);
}

void Wireless_HandleScanResult(void *arg0) {
    HandleScanResult(target_021a2b34, arg0);
}

void Wireless_OnChannelEventState5C(void *arg0) {
    target_02020610(target_021a2b34, arg0);
}

void HandleChannelStateEvent(void *arg0, void *arg1) {
    u16 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u16 *, 2);
    switch (temp_r1) {
    case 0:
        return;
    case 8:
        RequestChannelState(arg0, 1);
        return;
    }
}

void Wireless_OnChannelEventState5A(void *arg0) {
    target_020202fc(target_021a2b34, arg0);
}

void Wireless_HandleDisconnectEvent(void *arg0) {
    HandleDisconnectEvent(target_021a2b34, arg0);
}

void Wireless_HandleChannelReplyFlags(void *arg0) {
    HandleChannelReplyFlags(target_021a2b34, arg0);
}

void OnChannelEventState5C(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xB);
        return;
    }
    FlagChannelEventMatch(arg0, 0xB);
}

void Wireless_OnChannelEventState1A(void *arg0) {
    target_0201ffa0(target_021a2b34, arg0);
}

void Wireless_OnChannelStepResult(void *arg0) {
    OnChannelStepResult(target_021a2b34, arg0);
}

