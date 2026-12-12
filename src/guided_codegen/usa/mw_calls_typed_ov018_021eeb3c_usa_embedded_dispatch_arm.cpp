/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSongArrangementResources ov018_021eeb3c_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define FreeHeapLocked target_0200274c
#define ReleaseImageBuffer target_01ff8364
#define DestroySceneWidgetResources target_02035ad4
#define SetBgLayersVisibility_021f4430 target_021f4430
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern u8 gMessageBank[];
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(...);
extern "C" void ReleaseTileBuffer(...);
extern "C" void FreeResourceSlot(...);
extern "C" void DestroySceneWidgetResources(...);
extern "C" void SetBgLayersVisibility_021f4430(...);

/* The widget list object at 0x38 (vtable38); only slot 9 is called. */
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};

/* Message banks the arrangement scene loads (InitSongArrangementScene). */
#define ARRANGE_MESSAGES_A 22
#define ARRANGE_MESSAGES_B 23
#define ARRANGE_MESSAGES_C 19

/* Frees what InitSongArrangementScene loads: the widget resources, the
 * image buffer image24D8 and the six tile buffers images[0]-[5], the
 * widget list's contents (slot 9 of the object at 0x38), the palette and
 * texture blocks, and message banks 22, 23 and 19. */
extern "C" void ReleaseSongArrangementResources(ArrangementScene *scene)
{
  SetBgLayersVisibility_021f4430(scene, 16);
  DestroySceneWidgetResources(scene);
  ReleaseImageBuffer(scene->image24D8);
  ReleaseTileBuffer(&scene->images[0]);
  ReleaseTileBuffer(&scene->images[1]);
  ReleaseTileBuffer(&scene->images[2]);
  ReleaseTileBuffer(&scene->images[3]);
  ReleaseTileBuffer(&scene->images[4]);
  ReleaseTileBuffer(&scene->images[5]);
  ((DispatchSlot9 *)&scene->vtable38)->method_9();
  if (scene->paletteHandle != 0) {
    FreeHeapLocked(scene->paletteHandle);
    scene->paletteHandle = 0;
  }
  if (scene->textureHandle != 0) {
    FreeHeapLocked(scene->textureHandle);
    scene->textureHandle = 0;
  }
  FreeResourceSlot(((void *)gMessageBank), ARRANGE_MESSAGES_A);
  FreeResourceSlot(((void *)gMessageBank), ARRANGE_MESSAGES_B);
  FreeResourceSlot(((void *)gMessageBank), ARRANGE_MESSAGES_C);
}
