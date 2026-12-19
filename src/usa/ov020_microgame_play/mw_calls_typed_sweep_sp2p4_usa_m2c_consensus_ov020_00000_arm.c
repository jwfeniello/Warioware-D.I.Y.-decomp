/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameRuntimeScene ov020_021de8c8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMicrogameRuntimeSceneDeleting ov020_021debd8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructActiveMessage target_02012838
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructPalette target_0200794c
#define __cxa_vec_cleanup target_020b6020
#define DestructSoundPlayer target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructShelfMedia target_0203d6e4
#define DestructMicrogameRuntime target_01ff9ca0
#define ShutdownSceneThread target_021e08a8
#define gSound target_020ca010
#define DestructMotion target_0200cd04
#define DestructMicrogameDisplay target_02033344
#define DestructSceneBase target_0203553c
#define FreeSoundDataBuffers target_02005e68
#define OperatorDelete_02002878 target_02002878
#define gMicrogamePlayVtable target_021e7c5c
#define vtable_CGPBase_ov020 target_021e7dbc
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The scene's vtables (ov020 data): the scene's own, its control's (+0x38)
 * and its virtual base's. The virtual base sits right after the fields in
 * ov020's own objects (MicrogamePlay). */
#define gPlaySceneVtable gMicrogamePlayVtable
#define gPlayControlVtable target_021e7cbc
#define gPlayVirtualBaseVtable vtable_CGPBase_ov020

int ** DestructPalette(void *);
int ** DestructActiveMessage(void *);
int ** DestructDisplayContainer(void *);
extern void *gSound;
extern void *target_021e78cc;
extern void *gPlaySceneVtable;
extern void *gPlayControlVtable;
extern void *gPlayVirtualBaseVtable;
int DestructMicrogameRuntime(MicrogameRuntime *);
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
int DestructShelfMedia(void *);
void * DestructImageBuffer(CanvasSurface *);
void * DestructTilemap(void *);
void * DestructMicrogameDisplay(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void FreeSoundDataBuffers(void *);
void __cxa_vec_cleanup(void *, int, int, void *);
void ShutdownSceneThread(MicrogamePlay *);

/* The scene's destructor (vtable slot 0): restores the class's vtables,
 * shuts the thread down (ShutdownSceneThread), frees the sound data, then
 * destroys the members in reverse order: sounds, the display, the runtime
 * (DestructMicrogameRuntime, which is the runtime's destructor), the fade,
 * labels, buttons, widgets and lists, resources and canvas surfaces; last
 * the base class members. */
MicrogamePlay * DestructMicrogameRuntimeScene(MicrogamePlay *play) {
    play->vtable = &gPlaySceneVtable;
    *(void **)((unsigned char *)play + sizeof(MicrogamePlay)) = &gPlayVirtualBaseVtable;
    *(void **)play->control = &gPlayControlVtable;
    ShutdownSceneThread(play);
    FreeSoundDataBuffers(&gSound);
    DestructSoundPlayer(play->music2);
    DestructSoundPlayer(play->music);
    DestructSoundPlayer(play->effectSounds);
    DestructMicrogameDisplay(play->display);
    DestructMicrogameRuntime(&play->runtime);
    DestructSoundPlayer(play->fade.sound);
    DestructMotion(play->fade.motion);
    DestructSprite(&play->pauseButton);
    DestructActiveMessage(&play->labels[11]);
    DestructActiveMessage(&play->labels[10]);
    DestructActiveMessage(&play->labels[9]);
    DestructActiveMessage(&play->labels[8]);
    DestructActiveMessage(&play->labels[7]);
    DestructActiveMessage(&play->labels[6]);
    DestructActiveMessage(&play->labels[5]);
    DestructActiveMessage(&play->labels[4]);
    DestructActiveMessage(&play->labels[3]);
    DestructActiveMessage(&play->labels[2]);
    DestructActiveMessage(&play->labels[1]);
    DestructActiveMessage(&play->labels[0]);
    __cxa_vec_cleanup(play->roundButtons, 8, PLAY_BUTTON_SIZE, DestructShelfMedia);
    __cxa_vec_cleanup(play->cartridges, 48, PLAY_BUTTON_SIZE, DestructShelfMedia);
    DestructSprite(&play->openingPictures[4]);
    DestructSprite(&play->openingPictures[3]);
    DestructSprite(&play->openingPictures[2]);
    DestructSprite(&play->openingPictures[1]);
    DestructSprite(&play->openingPictures[0]);
    DestructDisplayContainer(&play->openingList);
    __cxa_vec_cleanup(play->scoreButtons, 2, PLAY_WIDGET_SIZE, DestructSprite);
    DestructDisplayContainer(&play->scorePanel);
    DestructDisplayContainer(&play->gameOverPanel);
    __cxa_vec_cleanup(play->pauseMenuItems, 3, PLAY_WIDGET_SIZE, DestructSprite);
    DestructDisplayContainer(&play->pauseMenu);
    __cxa_vec_cleanup(play->widgets2D04, 40, PLAY_WIDGET_SIZE, DestructSprite);
    DestructDisplayContainer(&play->list2C2C);
    DestructSprite(&play->commandText);
    DestructSprite(&play->countdown);
    DestructSprite(&play->widget27DC);
    DestructDisplayContainer(&play->stepList);
    DestructDisplayContainer(&play->list262C);
    DestructTilemap(play->bgResources[2]);
    DestructTilemap(play->bgResources[1]);
    DestructTilemap(play->bgResources[0]);
    DestructPalette(play->resources[5]);
    DestructPalette(play->resources[4]);
    DestructPalette(play->resources[3]);
    DestructPalette(play->resources[2]);
    DestructPalette(play->resources[1]);
    DestructPalette(play->resources[0]);
    DestructImageBuffer(&play->surfaces[3]);
    DestructImageBuffer(&play->surfaces[2]);
    DestructImageBuffer(&play->surfaces[1]);
    DestructImageBuffer(&play->surfaces[0]);
    DestructSceneBase(play, &target_021e78cc);
    return play;
}

/* The deleting destructor (vtable slot 1): the same, then frees the object. */
MicrogamePlay * DestructMicrogameRuntimeSceneDeleting(MicrogamePlay *play) {
    play->vtable = &gPlaySceneVtable;
    *(void **)((unsigned char *)play + sizeof(MicrogamePlay)) = &gPlayVirtualBaseVtable;
    *(void **)play->control = &gPlayControlVtable;
    ShutdownSceneThread(play);
    FreeSoundDataBuffers(&gSound);
    DestructSoundPlayer(play->music2);
    DestructSoundPlayer(play->music);
    DestructSoundPlayer(play->effectSounds);
    DestructMicrogameDisplay(play->display);
    DestructMicrogameRuntime(&play->runtime);
    DestructSoundPlayer(play->fade.sound);
    DestructMotion(play->fade.motion);
    DestructSprite(&play->pauseButton);
    DestructActiveMessage(&play->labels[11]);
    DestructActiveMessage(&play->labels[10]);
    DestructActiveMessage(&play->labels[9]);
    DestructActiveMessage(&play->labels[8]);
    DestructActiveMessage(&play->labels[7]);
    DestructActiveMessage(&play->labels[6]);
    DestructActiveMessage(&play->labels[5]);
    DestructActiveMessage(&play->labels[4]);
    DestructActiveMessage(&play->labels[3]);
    DestructActiveMessage(&play->labels[2]);
    DestructActiveMessage(&play->labels[1]);
    DestructActiveMessage(&play->labels[0]);
    __cxa_vec_cleanup(play->roundButtons, 8, PLAY_BUTTON_SIZE, DestructShelfMedia);
    __cxa_vec_cleanup(play->cartridges, 48, PLAY_BUTTON_SIZE, DestructShelfMedia);
    DestructSprite(&play->openingPictures[4]);
    DestructSprite(&play->openingPictures[3]);
    DestructSprite(&play->openingPictures[2]);
    DestructSprite(&play->openingPictures[1]);
    DestructSprite(&play->openingPictures[0]);
    DestructDisplayContainer(&play->openingList);
    __cxa_vec_cleanup(play->scoreButtons, 2, PLAY_WIDGET_SIZE, DestructSprite);
    DestructDisplayContainer(&play->scorePanel);
    DestructDisplayContainer(&play->gameOverPanel);
    __cxa_vec_cleanup(play->pauseMenuItems, 3, PLAY_WIDGET_SIZE, DestructSprite);
    DestructDisplayContainer(&play->pauseMenu);
    __cxa_vec_cleanup(play->widgets2D04, 40, PLAY_WIDGET_SIZE, DestructSprite);
    DestructDisplayContainer(&play->list2C2C);
    DestructSprite(&play->commandText);
    DestructSprite(&play->countdown);
    DestructSprite(&play->widget27DC);
    DestructDisplayContainer(&play->stepList);
    DestructDisplayContainer(&play->list262C);
    DestructTilemap(play->bgResources[2]);
    DestructTilemap(play->bgResources[1]);
    DestructTilemap(play->bgResources[0]);
    DestructPalette(play->resources[5]);
    DestructPalette(play->resources[4]);
    DestructPalette(play->resources[3]);
    DestructPalette(play->resources[2]);
    DestructPalette(play->resources[1]);
    DestructPalette(play->resources[0]);
    DestructImageBuffer(&play->surfaces[3]);
    DestructImageBuffer(&play->surfaces[2]);
    DestructImageBuffer(&play->surfaces[1]);
    DestructImageBuffer(&play->surfaces[0]);
    DestructSceneBase(play, &target_021e78cc);
    OperatorDelete_02002878(play);
    return play;
}
