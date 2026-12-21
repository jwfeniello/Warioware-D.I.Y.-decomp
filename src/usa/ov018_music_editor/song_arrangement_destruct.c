typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void ** DestructDisplayContainer(void *);
void ** DestructMask(void *);
void ** DestructEventProc(void *);
extern u8 target_0220a600[];
extern u8 vtable_CRTEditor_0220aa30[];
extern u8 vtable_CRTEditor[];
extern u8 vtable_CRTEditor_0220ab00[];
s32 DestructSoundPlayer(void *);
s32 DestructMotion(void *);
s32 DestructSprite(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void * DestructInstrumentPicker(void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
void ReleaseSongArrangementResources(void *);

/* Destructor of the arrangement scene: sets the three vtables back,
 * releases the scene's resources and destroys every member in reverse
 * order of construction (the source of the ArrangementScene layout). */
ArrangementScene *DestructSongArrangementScene(ArrangementScene *scene) {
    scene->vtable = vtable_CRTEditor_0220aa30;
    scene->vtable2245C = vtable_CRTEditor_0220ab00;
    scene->vtable38 = vtable_CRTEditor;
    ReleaseSongArrangementResources(scene);
    DestructEventProc(scene->textPanel);
    DestructMask(scene->sceneObject);
    DestructSprite(&scene->widget1BD60);
    DestructSoundPlayer(&scene->sound1BD44);
    DestructMotion(scene->listControl + 0x24);
    __cxa_vec_cleanup(scene->panPicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->panPickerList);
    __cxa_vec_cleanup(scene->volumePicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->volumePickerList);
    __cxa_vec_cleanup(scene->trackPicker, 0xD, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->trackPickerList);
    __cxa_vec_cleanup(scene->timeDigits, 6, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->timeDigitList);
    __cxa_vec_cleanup(scene->beatMarks, 0x3B, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->beatMarkList);
    __cxa_vec_cleanup(scene->widgets, ARRANGE_WIDGETS, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->widgetList);
    __cxa_vec_cleanup(scene->widgetsCE94, 0x10, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listCDBC);
    __cxa_vec_cleanup(scene->widgetsCADC, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listCA04);
    __cxa_vec_cleanup(scene->widgetsC724, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listC64C);
    __cxa_vec_cleanup(scene->widgetsC1FC, 3, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listC124);
    __cxa_vec_cleanup(scene->blankSlotButtons, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->blankSlotMenu);
    __cxa_vec_cleanup(scene->usedSlotButtons, 3, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->usedSlotMenu);
    __cxa_vec_cleanup(scene->songSettings, 6, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->songSettingsList);
    __cxa_vec_cleanup(scene->widgetsA90C, 4, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listA834);
    DestructInstrumentPicker(&scene->picker);
    DestructSoundPlayer(&scene->soundEffects);
    DestructSoundPlayer(&scene->trackSounds[MUSIC_RHYTHM_TRACK]);
    __cxa_vec_cleanup(scene->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestructSoundPlayer);
    DestructTilemap(&scene->images[5]);
    DestructTilemap(&scene->images[4]);
    DestructTilemap(&scene->images[3]);
    DestructTilemap(&scene->images[2]);
    DestructTilemap(&scene->images[1]);
    DestructTilemap(&scene->images[0]);
    DestructImageBuffer(scene->image24D8);
    DestructSceneBase(scene, target_0220a600);
    return scene;
}

/* The same, followed by OperatorDelete: the deleting destructor. */
ArrangementScene *DeleteSongArrangementScene(ArrangementScene *scene) {
    scene->vtable = vtable_CRTEditor_0220aa30;
    scene->vtable2245C = vtable_CRTEditor_0220ab00;
    scene->vtable38 = vtable_CRTEditor;
    ReleaseSongArrangementResources(scene);
    DestructEventProc(scene->textPanel);
    DestructMask(scene->sceneObject);
    DestructSprite(&scene->widget1BD60);
    DestructSoundPlayer(&scene->sound1BD44);
    DestructMotion(scene->listControl + 0x24);
    __cxa_vec_cleanup(scene->panPicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->panPickerList);
    __cxa_vec_cleanup(scene->volumePicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->volumePickerList);
    __cxa_vec_cleanup(scene->trackPicker, 0xD, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->trackPickerList);
    __cxa_vec_cleanup(scene->timeDigits, 6, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->timeDigitList);
    __cxa_vec_cleanup(scene->beatMarks, 0x3B, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->beatMarkList);
    __cxa_vec_cleanup(scene->widgets, ARRANGE_WIDGETS, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->widgetList);
    __cxa_vec_cleanup(scene->widgetsCE94, 0x10, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listCDBC);
    __cxa_vec_cleanup(scene->widgetsCADC, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listCA04);
    __cxa_vec_cleanup(scene->widgetsC724, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listC64C);
    __cxa_vec_cleanup(scene->widgetsC1FC, 3, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listC124);
    __cxa_vec_cleanup(scene->blankSlotButtons, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->blankSlotMenu);
    __cxa_vec_cleanup(scene->usedSlotButtons, 3, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->usedSlotMenu);
    __cxa_vec_cleanup(scene->songSettings, 6, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->songSettingsList);
    __cxa_vec_cleanup(scene->widgetsA90C, 4, 0x170, DestructSprite);
    DestructDisplayContainer(&scene->listA834);
    DestructInstrumentPicker(&scene->picker);
    DestructSoundPlayer(&scene->soundEffects);
    DestructSoundPlayer(&scene->trackSounds[MUSIC_RHYTHM_TRACK]);
    __cxa_vec_cleanup(scene->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestructSoundPlayer);
    DestructTilemap(&scene->images[5]);
    DestructTilemap(&scene->images[4]);
    DestructTilemap(&scene->images[3]);
    DestructTilemap(&scene->images[2]);
    DestructTilemap(&scene->images[1]);
    DestructTilemap(&scene->images[0]);
    DestructImageBuffer(scene->image24D8);
    DestructSceneBase(scene, target_0220a600);
    OperatorDelete_02002878(scene);
    return scene;
}

