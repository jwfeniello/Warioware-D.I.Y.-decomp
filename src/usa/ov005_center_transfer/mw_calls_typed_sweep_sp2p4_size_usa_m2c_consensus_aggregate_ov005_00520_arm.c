/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseStoreScrollArrow ov005_021f7120_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define ReleaseStoreScrollTrack ov005_021f7850_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define gNoCallback target_020bfc00
#define IsStoreListScrolling target_021f2d08
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define SetEntryAnimation target_02011960
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCSprite;        /* the type info of MenuSprite's class, probably */
int __dynamic_cast(int *, void *, void *, int);
int IsStoreListScrolling(CenterScene *);
void SetEntryAnimation(void *, int pressed, int);

/* An arrow of the store's scroll bar was let go: draws it unpressed and
 * ends its repeat. The screen stays locked while the list still moves. */
void ReleaseStoreScrollArrow(CenterScene *scene, MenuSprite *arrow) {
    void *control;

    control = arrow;
    if (arrow != 0) {
        control = (void *) __dynamic_cast((int *) control, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    SetEntryAnimation(control, 0, 0);
    arrow->release = gNoCallback;
    arrow->leave = gNoCallback;
    arrow->step = gNoCallback;
    if (IsStoreListScrolling(scene) != 0) {
        scene->root.flags = (unsigned char)(scene->root.flags | SCENE_CONTROL_LOCKED);
    }
}

/* The scroll bar's track was let go. */
void ReleaseStoreScrollTrack(CenterScene *scene, MenuSprite *track) {
    track->release = gNoCallback;
    track->leave = gNoCallback;
    track->step = gNoCallback;
    if (IsStoreListScrolling(scene) != 0) {
        scene->root.flags = (unsigned char)(scene->root.flags | SCENE_CONTROL_LOCKED);
    }
}
