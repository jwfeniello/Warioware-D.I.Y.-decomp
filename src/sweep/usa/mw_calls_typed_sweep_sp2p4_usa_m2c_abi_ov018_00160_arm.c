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
#define ConstructTempoTiming target_020346c0
#define ConstructSceneBase target_02035084
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructSoundMenuControl_021de6f0 target_021de6f0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"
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
M2C_UNK ConstructTempoTiming();
M2C_UNK ConstructSceneBase();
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
 * images, sound handles and the widget lists with their 0x170-byte widgets,
 * clears gMusicSong and target_021a2c20, and sets its fields to their
 * starting values: no picker open, picker volume 3 and pan 2 (the defaults
 * of a blank pattern). */
ArrangementScene *ConstructSongArrangementScene(ArrangementScene *scene) {
    ConstructResourceHandle(&scene->vtable2245C);
    ConstructSceneBase(scene, &target_0220a600);
    scene->vtable = &target_0220aa30; /* probably vtables */
    scene->vtable2245C = &target_0220ab00;
    scene->vtable38 = &target_0220aa90;
    ConstructImageBuffer(scene->image24D8);
    ConstructSceneControlBase(&scene->images[0]);
    ConstructSceneControlBase(&scene->images[1]);
    ConstructSceneControlBase(&scene->images[2]);
    ConstructSceneControlBase(&scene->images[3]);
    ConstructSceneControlBase(&scene->images[4]);
    ConstructSceneControlBase(&scene->images[5]);
    ConstructArrayElements(scene->trackSounds, MUSIC_MELODIC_TRACKS, 8, InitSoundHandle, DestroySoundHandle);
    InitSoundHandle(&scene->trackSounds[MUSIC_RHYTHM_TRACK]);
    InitSoundHandle(&scene->soundEffects);
    ConstructSoundMenuControl_021de6f0(&scene->picker);
    ConstructMenuControlBaseB(&scene->listA834);
    ConstructArrayElements(scene->widgetsA90C, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->songSettingsList);
    ConstructArrayElements(scene->songSettings, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->usedSlotMenu);
    ConstructArrayElements(scene->usedSlotButtons, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->blankSlotMenu);
    ConstructArrayElements(scene->blankSlotButtons, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->listC124);
    ConstructArrayElements(scene->widgetsC1FC, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->listC64C);
    ConstructArrayElements(scene->widgetsC724, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->listCA04);
    ConstructArrayElements(scene->widgetsCADC, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->listCDBC);
    ConstructArrayElements(scene->widgetsCE94, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->widgetList);
    ConstructArrayElements(scene->widgets, ARRANGE_WIDGETS, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->beatMarkList);
    ConstructArrayElements(scene->beatMarks, 0x3B, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->timeDigitList);
    ConstructArrayElements(scene->timeDigits, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->trackPickerList);
    ConstructArrayElements(scene->trackPicker, 0xD, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->volumePickerList);
    ConstructArrayElements(scene->volumePicker, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->panPickerList);
    ConstructArrayElements(scene->panPicker, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(scene->listControl);
    ConstructWidgetList_02011758(&scene->widget1BD60);
    ConstructSceneTextWidget(scene->sceneObject);
    InitPromptSprite(scene->textPanel);
    ConstructTempoTiming(&scene->timing);
    scene->paletteHandle = 0;
    scene->textureHandle = 0;
    scene->paletteFile = 0;
    scene->textureFile = 0;
    target_021a2c20 = NULL;
    gMusicSong = NULL;
    scene->mode = ARRANGE_NORMAL;
    scene->gridFlags[0] = 0;
    scene->gridFlags[1] = 0;
    scene->gridFlags[2] = 1;
    scene->gridFlags[3] = 0;
    scene->undoAvailable = 0;
    scene->redoAvailable = 0;
    scene->pickerTrack = 0;
    scene->pickerKind = PICKER_INSTRUMENT;
    scene->pickerInstrument = 0;
    scene->pickerVolume = 3;
    scene->pickerPan = 2;
    scene->pickerSongSaved = 0;
    scene->barDragAllowed = 1;
    scene->barDragActive = 0;
    scene->endDragActive = 0;
    scene->flags22458[0] = 1;
    scene->flags22458[1] = 0;
    return scene;
}

