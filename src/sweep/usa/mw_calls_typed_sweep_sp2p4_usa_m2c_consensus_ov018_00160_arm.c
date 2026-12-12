/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSongArrangementScene ov018_021ec908_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteSongArrangementScene ov018_021ecc1c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define DestructInstrumentPickerPanel target_021e0a34
#define ReleaseSongArrangementResources target_021eeb3c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

M2C_UNK ** DestructWidgetList_02012908(void *);
M2C_UNK ** DestroySceneObject(void *);
M2C_UNK ** DestructTextPanel(void *);
extern M2C_UNK target_0220a600;
extern M2C_UNK target_0220aa30;
extern M2C_UNK target_0220aa90;
extern M2C_UNK target_0220ab00;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneBase(void *, void *);
void * DestructInstrumentPickerPanel(void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSongArrangementResources(void *);

/* Destructor of the arrangement scene: sets the three vtables back,
 * releases the scene's resources and destroys every member in reverse
 * order of construction (the source of the ArrangementScene layout). */
ArrangementScene *DestructSongArrangementScene(ArrangementScene *scene) {
    scene->vtable = &target_0220aa30;
    scene->vtable2245C = &target_0220ab00;
    scene->vtable38 = &target_0220aa90;
    ReleaseSongArrangementResources(scene);
    DestructTextPanel(scene->textPanel);
    DestroySceneObject(scene->sceneObject);
    DestructWidget_02012898(&scene->widget1BD60);
    DestroySoundHandle(&scene->sound1BD44);
    DestroyMemberAt20(scene->listControl + 0x24);
    DestroyArray(scene->panPicker, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->panPickerList);
    DestroyArray(scene->volumePicker, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->volumePickerList);
    DestroyArray(scene->trackPicker, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->trackPickerList);
    DestroyArray(scene->timeDigits, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->timeDigitList);
    DestroyArray(scene->beatMarks, 0x3B, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->beatMarkList);
    DestroyArray(scene->widgets, ARRANGE_WIDGETS, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->widgetList);
    DestroyArray(scene->widgetsCE94, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listCDBC);
    DestroyArray(scene->widgetsCADC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listCA04);
    DestroyArray(scene->widgetsC724, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listC64C);
    DestroyArray(scene->widgetsC1FC, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listC124);
    DestroyArray(scene->blankSlotButtons, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->blankSlotMenu);
    DestroyArray(scene->usedSlotButtons, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->usedSlotMenu);
    DestroyArray(scene->songSettings, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->songSettingsList);
    DestroyArray(scene->widgetsA90C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listA834);
    DestructInstrumentPickerPanel(&scene->picker);
    DestroySoundHandle(&scene->soundEffects);
    DestroySoundHandle(&scene->trackSounds[MUSIC_RHYTHM_TRACK]);
    DestroyArray(scene->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestroySoundHandle);
    DestructImageBufferC(&scene->images[5]);
    DestructImageBufferC(&scene->images[4]);
    DestructImageBufferC(&scene->images[3]);
    DestructImageBufferC(&scene->images[2]);
    DestructImageBufferC(&scene->images[1]);
    DestructImageBufferC(&scene->images[0]);
    DestructImageBuffer(scene->image24D8);
    DestructSceneBase(scene, &target_0220a600);
    return scene;
}

/* The same, followed by OperatorDelete: the deleting destructor. */
ArrangementScene *DeleteSongArrangementScene(ArrangementScene *scene) {
    scene->vtable = &target_0220aa30;
    scene->vtable2245C = &target_0220ab00;
    scene->vtable38 = &target_0220aa90;
    ReleaseSongArrangementResources(scene);
    DestructTextPanel(scene->textPanel);
    DestroySceneObject(scene->sceneObject);
    DestructWidget_02012898(&scene->widget1BD60);
    DestroySoundHandle(&scene->sound1BD44);
    DestroyMemberAt20(scene->listControl + 0x24);
    DestroyArray(scene->panPicker, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->panPickerList);
    DestroyArray(scene->volumePicker, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->volumePickerList);
    DestroyArray(scene->trackPicker, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->trackPickerList);
    DestroyArray(scene->timeDigits, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->timeDigitList);
    DestroyArray(scene->beatMarks, 0x3B, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->beatMarkList);
    DestroyArray(scene->widgets, ARRANGE_WIDGETS, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->widgetList);
    DestroyArray(scene->widgetsCE94, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listCDBC);
    DestroyArray(scene->widgetsCADC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listCA04);
    DestroyArray(scene->widgetsC724, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listC64C);
    DestroyArray(scene->widgetsC1FC, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listC124);
    DestroyArray(scene->blankSlotButtons, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->blankSlotMenu);
    DestroyArray(scene->usedSlotButtons, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->usedSlotMenu);
    DestroyArray(scene->songSettings, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->songSettingsList);
    DestroyArray(scene->widgetsA90C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->listA834);
    DestructInstrumentPickerPanel(&scene->picker);
    DestroySoundHandle(&scene->soundEffects);
    DestroySoundHandle(&scene->trackSounds[MUSIC_RHYTHM_TRACK]);
    DestroyArray(scene->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestroySoundHandle);
    DestructImageBufferC(&scene->images[5]);
    DestructImageBufferC(&scene->images[4]);
    DestructImageBufferC(&scene->images[3]);
    DestructImageBufferC(&scene->images[2]);
    DestructImageBufferC(&scene->images[1]);
    DestructImageBufferC(&scene->images[0]);
    DestructImageBuffer(scene->image24D8);
    DestructSceneBase(scene, &target_0220a600);
    OperatorDelete_02002878(scene);
    return scene;
}

