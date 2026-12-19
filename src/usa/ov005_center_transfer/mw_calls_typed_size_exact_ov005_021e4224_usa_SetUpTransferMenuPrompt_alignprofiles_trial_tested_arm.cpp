/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferTransitionPrompt ov005_021e4224_usa_SetUpTransferMenuPrompt_v0
#define SetTransferSlotEnabled target_0220185c
#define gSaveRecord2000 target_021a4d24
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define StartMotionDelay target_0200f274
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
/* NAMES END */
struct Receiver {
    unsigned char base[56];
};

struct Parent {
    int entry;
};

struct Scene : Receiver, Parent {};

typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
#include "generated/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSaveRecord2000[], gSaveManager[];
extern Action target_02205fa0[];
extern MemberCallbackRecord target_02206188, gNoCallback;
void SetTransferSlotEnabled(u8 *, int, int, int), StartMotionDelay(u8 *, int),
    ConfigureTransferTransition(u8 *, MemberCallbackRecord, int, int, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" void StartTransferTransitionPrompt(u8 *s) {
    if (*(int *)(s + 0x25e0) < 1) {
        SetTransferSlotEnabled(s, 0, 0, 0);
        SetTransferSlotEnabled(s, 1, 0, 0);
        *(u8 **)(s + 0x2684) = (u8 *)(Parent *)(Scene *)s;
        StartMotionDelay(s + 0x262c, 8);
        *(Callback *)(s + 0x26e0) = static_cast<Callback>(target_02205fa0[62]);
        s[0x264c] |= 128;
    } else {
        u8 *p = gSaveManager;
        if (gSaveRecord2000[0xb1f] != 2) {
            p[0x2b1f] = 2;
            p[0x28b08] = 1;
        }
        ConfigureTransferTransition(s, target_02206188, 1, 0, 1);
        SetTransferPromptCallback(s, 0, gNoCallback);
        s[0x3218] &= ~1;
    }
}
