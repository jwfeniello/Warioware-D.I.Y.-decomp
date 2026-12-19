/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCenterScene ov005_021e0e18_usa_global_method_raw
#define gSound target_020ca010
#define gLid target_021a2b3c
#define UpdateServerClock target_02201128
#define DimBehindWindow target_021fb7d8
#define UpdateMessageWindow target_020437b0
#define UpdateDelayedSound target_02201d80
#define WatchLinkErrors target_021ffc6c
#define UpdateSignalStrength target_02201b84
#define IsChannelIdle target_0201dc28
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31AA target_0202649c
#define gMpMgr target_021a2b34
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/center.h"
struct LidFlags {
    unsigned char pad[4];
    unsigned char busy;
    unsigned char low : 3;
    unsigned char bad : 1;                 /* a connection is up: do not sleep */
    unsigned char mid : 3;
    unsigned char good : 1;
};
struct Control {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void update(int);
};
/* gSound; the struct name is part of the link name of its method. */
struct Object_020ca010 {
    void method_0200620c(int volume, int frames);
};
extern "C" {
void UpdateServerClock(CenterScene *);
void DimBehindWindow(CenterScene *);
unsigned char UpdateMessageWindow(unsigned char *);
void UpdateDelayedSound(CenterScene *);
void WatchLinkErrors(CenterScene *);
void UpdateSignalStrength(CenterScene *);
int IsChannelIdle(void *);
void *GetTransferContext_020263b8();
unsigned char Transfer_GetByte31AA(void *);
extern CenterWork *gCenterWork;
extern LidFlags gLid;
extern void *gMpMgr;
extern unsigned char target_0219f010[];    /* + 0xDC: the master volume */
extern Object_020ca010 gSound;
}

/* CCenter's virtual slot 5, every frame: the clock, the timers, the
 * message window, the loss of the partner, and the controls. The DS may
 * only sleep while no connection is up; with the lid closed the sound is
 * off. */
extern "C" void UpdateCenterScene(CenterScene *scene) {
    UpdateServerClock(scene);
    if (gCenterWork->store.loadDelay > 0)
        gCenterWork->store.loadDelay -= 1;
    scene->timer += 1;
    scene->topScreenSets = 0;
    scene->boardScreenSets = 0;
    if (scene->loaded == 0) {
        for (int i = 0; i < 8; i++) {
            if (scene->uploadLayer[i] == 0)
                gBgLayers[i].visible = 0;
        }
    }
    DimBehindWindow(scene);
    UpdateMessageWindow(scene->base.messageWindow);
    UpdateDelayedSound(scene);
    WatchLinkErrors(scene);
    if (scene->saveIdle != 0)
        scene->footerList.flags &= ~SCENE_CONTROL_LOCKED;
    scene->stepRan = scene->stepSet == 0;
    /* the frame time, in the virtual base at vtable[-3] */
    ((Control *)&scene->base.control)->update(*(int *)((unsigned char *)scene + (*(int **)scene)[-3] + 0x1c));
    UpdateSignalStrength(scene);
    if (gLid.busy == 0) {
        bool ok = true;
        if (IsChannelIdle(gMpMgr) == 0)
            ok = false;
        if (Transfer_GetByte31AA(GetTransferContext_020263b8()) == 0)
            ok = false;
        gLid.bad = !ok;
        gLid.good = ok;
        gSound.method_0200620c(*(int *)(target_0219f010 + 0xdc), 0);
    } else {
        gSound.method_0200620c(0, 0);
    }
    scene->loaded = 0;
}
