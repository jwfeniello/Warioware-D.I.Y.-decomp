/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSongArrangementScene ov018_021ec4d4_usa_m2c_abi_sweep_sp2p4_natural
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructSceneControlBase target_02008c18
#define InitSoundHandle target_02005b54
#define gMusicSong target_021a2c1c
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define DestroySoundHandle target_02005b70
#define ConstructListControl target_02011f90
#define ConstructFadeState target_020346c0
#define ConstructSceneBaseControls target_02035084
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructSoundMenuControl_021de6f0 target_021de6f0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music.h"
typedef signed char s8;
typedef s32 M2C_UNK;
#define FIELD(type, offset) (*(type *)(scene + (offset)))
#define NULL 0

M2C_UNK ConstructImageBuffer();
M2C_UNK ConstructResourceHandle();
M2C_UNK InitSoundHandle();
M2C_UNK DestroySoundHandle();
M2C_UNK ConstructSceneControlBase();
M2C_UNK ConstructMenuControlBaseB();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK ConstructListControl();
M2C_UNK DestructWidget_02012898();
M2C_UNK ConstructFadeState();
M2C_UNK ConstructSceneBaseControls();
M2C_UNK ConstructSceneTextWidget();
M2C_UNK InitPromptSprite();
M2C_UNK ConstructArrayElements();
M2C_UNK ConstructSoundMenuControl_021de6f0();
extern M2C_UNK *target_021a2c20;
extern M2C_UNK target_0220a600;
extern M2C_UNK target_0220aa30;
extern M2C_UNK target_0220aa90;
extern M2C_UNK target_0220ab00;
extern MusicSong *gMusicSong;

/* Constructor of the song arrangement scene: builds its base controls,
 * image buffer, sound handles and the lists of 0x170-byte widgets (for
 * example 0x34 at 0xe66c and 0x3b at 0x13204), clears gMusicSong and
 * target_021a2c20, and sets its fields to their starting values (volume
 * index 3 and pan index 2, the defaults of a blank pattern). */
void *ConstructSongArrangementScene(u8 *scene) {
    ConstructResourceHandle(scene + 0x2245C);
    ConstructSceneBaseControls(scene, &target_0220a600);
    FIELD(M2C_UNK *, 0) = &target_0220aa30; /* probably vtables */
    FIELD(M2C_UNK *, 0x2245C) = &target_0220ab00;
    FIELD(M2C_UNK *, 0x38) = &target_0220aa90;
    ConstructImageBuffer(scene + 0x24D8);
    ConstructSceneControlBase(scene + 0x2500);
    ConstructSceneControlBase(scene + 0x2514);
    ConstructSceneControlBase(scene + 0x2528);
    ConstructSceneControlBase(scene + 0x253C);
    ConstructSceneControlBase(scene + 0x2550);
    ConstructSceneControlBase(scene + 0x2564);
    ConstructArrayElements(scene + 0x2578, 4, 8, InitSoundHandle, DestroySoundHandle); /* 4 sound handles */
    InitSoundHandle(scene + 0x2598);
    InitSoundHandle(scene + 0x25A0);
    ConstructSoundMenuControl_021de6f0(scene + 0x25A8);
    ConstructMenuControlBaseB(scene + 0xA834);
    ConstructArrayElements(scene + 0xA90C, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xAECC);
    ConstructArrayElements(scene + 0xAFA4, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xB844);
    ConstructArrayElements(scene + 0xB91C, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xBD6C);
    ConstructArrayElements(scene + 0xBE44, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xC124);
    ConstructArrayElements(scene + 0xC1FC, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xC64C);
    ConstructArrayElements(scene + 0xC724, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xCA04);
    ConstructArrayElements(scene + 0xCADC, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xCDBC);
    ConstructArrayElements(scene + 0xCE94, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0xE594);
    ConstructArrayElements(scene + 0xE66C, 0x34, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0x1312C);
    ConstructArrayElements(scene + 0x13204, 0x3B, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0x186D4);
    ConstructArrayElements(scene + 0x187AC, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0x1904C);
    ConstructArrayElements(scene + 0x19124, 0xD, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0x1A3D4);
    ConstructArrayElements(scene + 0x1A4AC, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(scene + 0x1B02C);
    ConstructArrayElements(scene + 0x1B104, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(scene + 0x1BC84);
    ConstructWidgetList_02011758(scene + 0x1BD60);
    ConstructSceneTextWidget(scene + 0x1BED0);
    InitPromptSprite(scene + 0x1C2C0);
    ConstructFadeState(scene + 0x1C5E4);
    FIELD(s32, 0x24C8) = 0;
    FIELD(s32, 0x24CC) = 0;
    FIELD(s32, 0x24D0) = 0;
    FIELD(s32, 0x24D4) = 0;
    target_021a2c20 = NULL;
    gMusicSong = NULL;
    FIELD(s32, 0x1C5CC) = 0;
    FIELD(s8, 0x1C5D0) = 0;
    FIELD(s8, 0x1C5D1) = 0;
    FIELD(s8, 0x1C5D2) = 1;
    FIELD(s8, 0x1C5D3) = 0;
    FIELD(s8, 0x209E8) = 0;
    FIELD(s8, 0x209E9) = 0;
    FIELD(s32, 0x209EC) = 0;
    FIELD(s32, 0x209F0) = 0;
    FIELD(s32, 0x209F4) = 0;
    FIELD(s32, 0x209F8) = 3; /* volume index shown in the picker */
    FIELD(s32, 0x209FC) = 2; /* pan index shown in the picker */
    FIELD(s8, 0x2244B) = 0;
    FIELD(s8, 0x22455) = 1;
    FIELD(s8, 0x22456) = 0;
    FIELD(s8, 0x22457) = 0;
    FIELD(s8, 0x22458) = 1;
    FIELD(s8, 0x22459) = 0;
    return scene;
}

