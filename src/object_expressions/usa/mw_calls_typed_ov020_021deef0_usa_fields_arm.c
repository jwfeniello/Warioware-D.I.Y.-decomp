/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameRuntimeSceneBase ov020_021deef0_usa_fields
#define DestructControlWithVirtualCleanup target_02012838_a1
#define DestructWidget_02012898 target_02012898_a1
#define DestructWidgetList_02012908 target_02012908_a1
#define DestructPaletteResource target_0200794c_a1
#define DestroyArray target_020b6020_a4
#define DestroySoundHandle target_02005b70_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructImageBufferC target_02008c44_a1
#define DestructWidget_0203d6e4 target_0203d6e4
#define DestructMicrogameRuntime target_01ff9ca0_a1
#define DestroyMemberAt20 target_0200cd04_a1
#define DestructMicrogameDisplay target_02033344_a1
#define DestructSceneBase target_0203553c_a2
#define FreeSoundDataBuffers target_02005e68_a1
#define ShutdownSceneThread target_021e08a8_a1
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The control's vtable (ov020 data). */
#define gPlayControlVtable target_021e7cbc

extern int ** DestructControlWithVirtualCleanup(void *);
extern int ** DestructWidgetList_02012908(void *);
extern int DestructMicrogameRuntime(MicrogameRuntime *);
extern int DestroySoundHandle(void *);
extern int DestroyMemberAt20(void *);
/* DestructWidget_02012898 again under the plain link name: the array calls
 * pass target_02012898 while the direct calls use DestructWidget_02012898, and
 * same_code tells the two relocations apart. */
extern int target_02012898();
extern int DestructWidget_02012898(void *);
extern int DestructWidget_0203d6e4();
extern unsigned int * DestructImageBuffer(CanvasSurface *);
extern unsigned int * DestructPaletteResource(void *);
extern unsigned int * DestructImageBufferC(void *);
extern unsigned char * DestructMicrogameDisplay(void *);
extern unsigned char target_020ca010[];
extern unsigned char gPlayControlVtable[];
extern void * DestructSceneBase(void *, void *);
extern void FreeSoundDataBuffers(void *);
extern void DestroyArray(void *, int, int, void *);
extern void ShutdownSceneThread(MicrogamePlay *);

/* The scene's base-object destructor, run by a subclass's destructor with
 * its table of vtables (`vtables`): takes the scene's vtable and the virtual
 * base's from that table (the virtual base found through vtable[-3]), sets
 * the control's, then destroys the members as DestructMicrogameRuntimeScene
 * does and passes the rest of the table to the base class. */
void * DestructMicrogameRuntimeSceneBase(MicrogamePlay *play, void **vtables)
{
  play->vtable = (void **)vtables[0];
  *(void **)((unsigned char *)play + PLAY_VIRTUAL_BASE_OFFSET(play)) = vtables[7];
  *(void **)play->control = gPlayControlVtable;
  ShutdownSceneThread(play);
  FreeSoundDataBuffers(target_020ca010);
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
  DestroyArray(play->scoreButtons, 2, PLAY_WIDGET_SIZE, target_02012898);
  DestructWidgetList_02012908(&play->scorePanel);
  DestructWidgetList_02012908(&play->gameOverPanel);
  DestroyArray(play->pauseMenuItems, 3, PLAY_WIDGET_SIZE, target_02012898);
  DestructWidgetList_02012908(&play->pauseMenu);
  DestroyArray(play->widgets2D04, 40, PLAY_WIDGET_SIZE, target_02012898);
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
  DestructSceneBase(play, vtables + 1);
  return play;
}
