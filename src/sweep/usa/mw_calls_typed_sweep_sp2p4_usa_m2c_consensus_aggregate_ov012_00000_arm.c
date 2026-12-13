/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMicrogameMaker ov012_021df8bc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StepLengthPickerBlink ov012_021e3114_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define StartLengthPreview target_021e2da4
#define CopyTilemap target_02008fe0
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gNoCallback;
extern s32 gMakerInfoItem;
extern s32 gMakerAssemblyItem;
extern s32 gMakerArtItem;
extern s32 gMakerTab;
extern s32 gMakerItemIcon;
extern u8 gMakerImporting;
void CopyTilemap(void *, s32, s32, void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void target_021e00d8(void *);
void StartLengthPreview(void *);

/* The scene mode the manager reports (manager + 0x74) when the hub is
 * entered from scene 0x1C; probably the help screen
 * (ExitSceneWithAnimationMode0 requests 0x1C). */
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
    target_021e00d8(scene);
    ShowControlWithParams(&scene->fade, 1, 0x10, 1, 1U);
    scene->fade.done = gNoCallback;
}

/* Length picker step: alternates the two blinkTilemaps on sub BG0 every
 * 0x4000 ticks; after 30 frames it stops and starts the panel animation
 * (StartLengthPreview). */
void StepLengthPickerBlink(MicrogameMaker *scene) {
    s32 timer;
    s32 time;

    /* The divisions are written out as the shifts the compiler makes for
     * them (timer / 0x4000 and time / 0x1000, rounded toward zero); the
     * plain division compiles differently here. */
    timer = scene->lengthPicker.timer;
    CopyTilemap(&gSubBg0, 4, 4, (void *) ((((((s32) (timer + ((u32) (timer >> 0xB) >> 0x14)) >> 0xE) & 1) * 0x14) + (s32) scene->blinkTilemaps)));
    time = scene->lengthPicker.timer;
    if ((s32) ((s32) (time + ((u32) (time >> 0xB) >> 0x14)) >> 0xC) < 30) {
        return;
    }
    scene->lengthPicker.step = gNoCallback;
    StartLengthPreview(scene);
}
