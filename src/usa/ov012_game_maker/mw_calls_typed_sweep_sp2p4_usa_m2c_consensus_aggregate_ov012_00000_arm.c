/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMicrogameMaker ov012_021df8bc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StepLengthPickerBlink ov012_021e3114_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define StartLengthPreview target_021e2da4
#define CopyTilemap target_02008fe0
#define StartDisplayFade target_02012198
#define SetUpMicrogameMaker target_021e00d8
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gNoCallback;
extern s32 gMakerInfoItem;
extern s32 gMakerAssemblyItem;
extern s32 gMakerArtItem;
extern s32 gMakerTab;
extern s32 gMakerItemIcon;
extern u8 gMakerImporting;
void CopyTilemap(void *, s32, s32, void *);
void StartDisplayFade(void *, s32, s32, s32, u8);
void SetUpMicrogameMaker(void *);
void StartLengthPreview(void *);

/* The scene mode the manager reports (manager + 0x74) when the hub is
 * entered from scene 0x1C; probably the help screen
 * (OpenShipScreenForGame requests 0x1C). */
#define MAKER_FROM_SCENE_1C 0x1C

/* Starts the hub. Unless it comes back from scene 0x1C, the session
 * globals go back to the art tab with the background chosen. Then the
 * setup (021e00d8) builds the screen and the fade opens it. */
void StartMicrogameMaker(MicrogameMaker *scene) {
    if (*(s32 *)((u8 *)scene->base.manager + 0x74) != MAKER_FROM_SCENE_1C) {
        gMakerTab = MAKER_TAB_ART;
        gMakerItemIcon = MAKER_ICON_BACKGROUND;
        gMakerImporting = 0;
        gMakerArtItem = MAKER_ART_BACKGROUND;
        gMakerAssemblyItem = 0;
        gMakerInfoItem = 0;
    }
    SetUpMicrogameMaker(scene);
    StartDisplayFade(&scene->fade, 1, 0x10, 1, 1U);
    scene->fade.done = gNoCallback;
}

/* Length picker step: alternates the two blinkTilemaps on sub BG0 every 4
 * frames; after 30 frames it stops and starts the panel animation
 * (StartLengthPreview). */
void StepLengthPickerBlink(MicrogameMaker *scene) {
    s32 timer;
    s32 time;

    timer = scene->lengthPicker.timer;
    CopyTilemap(&gSubBg0, 4, 4, &scene->blinkTilemaps[((timer / 0x1000) >> 2) & 1]);
    time = scene->lengthPicker.timer;
    if (time / 0x1000 < 30) {
        return;
    }
    scene->lengthPicker.step = gNoCallback;
    StartLengthPreview(scene);
}
