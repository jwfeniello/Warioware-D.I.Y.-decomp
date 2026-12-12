/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameRuntimeScene ov020_021de8c8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMicrogameRuntimeSceneDeleting ov020_021debd8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructControlWithVirtualCleanup target_02012838
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestructPaletteResource target_0200794c
#define DestroyArray target_020b6020
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructWidget_0203d6e4 target_0203d6e4
#define DestructMicrogameRuntime target_01ff9ca0
#define ShutdownSceneThread target_021e08a8
#define DestroyMemberAt20 target_0200cd04
#define DestructMicrogameDisplay target_02033344
#define DestructSceneBase target_0203553c
#define FreeSoundDataBuffers target_02005e68
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The scene's vtables (ov020 data): the scene's own, its control's (+0x38)
 * and its virtual base's. The virtual base sits right after the fields in
 * ov020's own objects (MicrogamePlay). */
#define gPlaySceneVtable target_021e7c5c
#define gPlayControlVtable target_021e7cbc
#define gPlayVirtualBaseVtable target_021e7dbc

typedef int M2C_UNK;
M2C_UNK ** DestructPaletteResource(void *);
M2C_UNK ** DestructControlWithVirtualCleanup(void *);
M2C_UNK ** DestructWidgetList_02012908(void *);
extern void *target_020ca010;
extern void *target_021e78cc;
extern void *gPlaySceneVtable;
extern void *gPlayControlVtable;
extern void *gPlayVirtualBaseVtable;
int DestructMicrogameRuntime(MicrogameRuntime *);
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
int DestructWidget_0203d6e4(void *);
void * DestructImageBuffer(CanvasSurface *);
void * DestructImageBufferC(void *);
void * DestructMicrogameDisplay(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void FreeSoundDataBuffers(void *);
void DestroyArray(void *, int, int, void *);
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
    FreeSoundDataBuffers(&target_020ca010);
    DestroySoundHandle(play->music2);
    DestroySoundHandle(play->music);
    DestroySoundHandle(play->effectSounds);
    DestructMicrogameDisplay(play->display);
    DestructMicrogameRuntime(&play->runtime);
    DestroySoundHandle(play->fade.sound);
    DestroyMemberAt20(play->fade.motion);
    DestructWidget_02012898(&play->pauseButton);
    DestructControlWithVirtualCleanup(&play->labels[11]);
    DestructControlWithVirtualCleanup(&play->labels[10]);
    DestructControlWithVirtualCleanup(&play->labels[9]);
    DestructControlWithVirtualCleanup(&play->labels[8]);
    DestructControlWithVirtualCleanup(&play->labels[7]);
    DestructControlWithVirtualCleanup(&play->labels[6]);
    DestructControlWithVirtualCleanup(&play->labels[5]);
    DestructControlWithVirtualCleanup(&play->labels[4]);
    DestructControlWithVirtualCleanup(&play->labels[3]);
    DestructControlWithVirtualCleanup(&play->labels[2]);
    DestructControlWithVirtualCleanup(&play->labels[1]);
    DestructControlWithVirtualCleanup(&play->labels[0]);
    DestroyArray(play->roundButtons, 8, PLAY_BUTTON_SIZE, DestructWidget_0203d6e4);
    DestroyArray(play->buttons7844, 48, PLAY_BUTTON_SIZE, DestructWidget_0203d6e4);
    DestructWidget_02012898(&play->widgets7114[4]);
    DestructWidget_02012898(&play->widgets7114[3]);
    DestructWidget_02012898(&play->widgets7114[2]);
    DestructWidget_02012898(&play->widgets7114[1]);
    DestructWidget_02012898(&play->widgets7114[0]);
    DestructWidgetList_02012908(&play->list703C);
    DestroyArray(play->scoreButtons, 2, PLAY_WIDGET_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(&play->scorePanel);
    DestructWidgetList_02012908(&play->gameOverPanel);
    DestroyArray(play->pauseMenuItems, 3, PLAY_WIDGET_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(&play->pauseMenu);
    DestroyArray(play->widgets2D04, 40, PLAY_WIDGET_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(&play->list2C2C);
    DestructWidget_02012898(&play->commandText);
    DestructWidget_02012898(&play->countdown);
    DestructWidget_02012898(&play->widget27DC);
    DestructWidgetList_02012908(&play->stepList);
    DestructWidgetList_02012908(&play->list262C);
    DestructImageBufferC(play->bgResources[2]);
    DestructImageBufferC(play->bgResources[1]);
    DestructImageBufferC(play->bgResources[0]);
    DestructPaletteResource(play->resources[5]);
    DestructPaletteResource(play->resources[4]);
    DestructPaletteResource(play->resources[3]);
    DestructPaletteResource(play->resources[2]);
    DestructPaletteResource(play->resources[1]);
    DestructPaletteResource(play->resources[0]);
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
    FreeSoundDataBuffers(&target_020ca010);
    DestroySoundHandle(play->music2);
    DestroySoundHandle(play->music);
    DestroySoundHandle(play->effectSounds);
    DestructMicrogameDisplay(play->display);
    DestructMicrogameRuntime(&play->runtime);
    DestroySoundHandle(play->fade.sound);
    DestroyMemberAt20(play->fade.motion);
    DestructWidget_02012898(&play->pauseButton);
    DestructControlWithVirtualCleanup(&play->labels[11]);
    DestructControlWithVirtualCleanup(&play->labels[10]);
    DestructControlWithVirtualCleanup(&play->labels[9]);
    DestructControlWithVirtualCleanup(&play->labels[8]);
    DestructControlWithVirtualCleanup(&play->labels[7]);
    DestructControlWithVirtualCleanup(&play->labels[6]);
    DestructControlWithVirtualCleanup(&play->labels[5]);
    DestructControlWithVirtualCleanup(&play->labels[4]);
    DestructControlWithVirtualCleanup(&play->labels[3]);
    DestructControlWithVirtualCleanup(&play->labels[2]);
    DestructControlWithVirtualCleanup(&play->labels[1]);
    DestructControlWithVirtualCleanup(&play->labels[0]);
    DestroyArray(play->roundButtons, 8, PLAY_BUTTON_SIZE, DestructWidget_0203d6e4);
    DestroyArray(play->buttons7844, 48, PLAY_BUTTON_SIZE, DestructWidget_0203d6e4);
    DestructWidget_02012898(&play->widgets7114[4]);
    DestructWidget_02012898(&play->widgets7114[3]);
    DestructWidget_02012898(&play->widgets7114[2]);
    DestructWidget_02012898(&play->widgets7114[1]);
    DestructWidget_02012898(&play->widgets7114[0]);
    DestructWidgetList_02012908(&play->list703C);
    DestroyArray(play->scoreButtons, 2, PLAY_WIDGET_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(&play->scorePanel);
    DestructWidgetList_02012908(&play->gameOverPanel);
    DestroyArray(play->pauseMenuItems, 3, PLAY_WIDGET_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(&play->pauseMenu);
    DestroyArray(play->widgets2D04, 40, PLAY_WIDGET_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(&play->list2C2C);
    DestructWidget_02012898(&play->commandText);
    DestructWidget_02012898(&play->countdown);
    DestructWidget_02012898(&play->widget27DC);
    DestructWidgetList_02012908(&play->stepList);
    DestructWidgetList_02012908(&play->list262C);
    DestructImageBufferC(play->bgResources[2]);
    DestructImageBufferC(play->bgResources[1]);
    DestructImageBufferC(play->bgResources[0]);
    DestructPaletteResource(play->resources[5]);
    DestructPaletteResource(play->resources[4]);
    DestructPaletteResource(play->resources[3]);
    DestructPaletteResource(play->resources[2]);
    DestructPaletteResource(play->resources[1]);
    DestructPaletteResource(play->resources[0]);
    DestructImageBuffer(&play->surfaces[3]);
    DestructImageBuffer(&play->surfaces[2]);
    DestructImageBuffer(&play->surfaces[1]);
    DestructImageBuffer(&play->surfaces[0]);
    DestructSceneBase(play, &target_021e78cc);
    OperatorDelete_02002878(play);
    return play;
}
