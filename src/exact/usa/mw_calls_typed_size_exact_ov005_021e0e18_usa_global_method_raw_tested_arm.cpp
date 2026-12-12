/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSceneConnection ov005_021e0e18_usa_global_method_raw
#define UpdateTransferLocalClock target_02201128
#define UpdateTransferDisplayBrightness target_021fb7d8
#define UpdateMenuTextScroll target_020437b0
#define TickDelayedTransferSound target_02201d80
#define UpdateTransferConnectionActions target_021ffc6c
#define UpdateTransferRemainingCounter target_02201b84
#define IsChannelIdle target_0201dc28
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31AA target_0202649c
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

struct Slot { u8 pad[0x10]; u8 flag; u8 pad2[3]; };
struct Flags {
    u8 pad[4];
    u8 busy;
    u8 low : 3;
    u8 bad : 1;
    u8 mid : 3;
    u8 good : 1;
};
struct Member {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(int);
};
struct Object_020ca010 {
    void method_0200620c(s32, s32);
};

extern "C" {
void UpdateTransferLocalClock(u8 *);
void UpdateTransferDisplayBrightness(u8 *);
u8 UpdateMenuTextScroll(u8 *);
void TickDelayedTransferSound(u8 *);
void UpdateTransferConnectionActions(u8 *);
void UpdateTransferRemainingCounter(u8 *);
s32 IsChannelIdle(void *);
void *GetTransferContext_020263b8();
u8 Transfer_GetByte31AA(void *);
extern u8 *target_021a2b90;
extern Slot gBgLayers[];
extern Flags target_021a2b3c;
extern void *target_021a2b34;
extern u8 target_0219f010[];
extern Object_020ca010 target_020ca010;
}

extern "C" void UpdateTransferSceneConnection(u8 *arg0) {
    UpdateTransferLocalClock(arg0);
    if (*(int *)(target_021a2b90 + 0x1da4) > 0)
        *(int *)(target_021a2b90 + 0x1da4) -= 1;
    *(int *)(arg0 + 0x2534) += 1;
    *(int *)(arg0 + 0x28d1c) = 0;
    *(int *)(arg0 + 0x28d20) = 0;
    if (arg0[0x2530] == 0) {
        for (int i = 0; i < 8; i++) {
            if (arg0[i + 0x28d24] == 0)
                gBgLayers[i].flag = 0;
        }
    }
    UpdateTransferDisplayBrightness(arg0);
    UpdateMenuTextScroll(arg0 + 0x23e8);
    TickDelayedTransferSound(arg0);
    UpdateTransferConnectionActions(arg0);
    if (arg0[0x2551] != 0)
        arg0[0x4a24] &= ~0x80;
    arg0[0x254d] = arg0[0x254e] == 0;
    ((Member *)(arg0 + 0x38))->f3(*(int *)(arg0 + (*(int **)arg0)[-3] + 0x1c));
    UpdateTransferRemainingCounter(arg0);
    if (target_021a2b3c.busy == 0) {
        bool ok = true;
        if (IsChannelIdle(target_021a2b34) == 0)
            ok = false;
        if (Transfer_GetByte31AA(GetTransferContext_020263b8()) == 0)
            ok = false;
        target_021a2b3c.bad = !ok;
        target_021a2b3c.good = ok;
        target_020ca010.method_0200620c(*(s32 *)(target_0219f010 + 0xdc), 0);
    } else {
        target_020ca010.method_0200620c(0, 0);
    }
    arg0[0x2530] = 0;
}
