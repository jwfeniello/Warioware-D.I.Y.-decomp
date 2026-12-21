typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern u8 gMessageBank[];
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(...);
extern "C" void ReleaseTilemapCells(...);
extern "C" void FreeMessageBank(...);
extern "C" void DestroySceneWidgetResources(...);
extern "C" void FadeArrangementVoices(...);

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
  FadeArrangementVoices(scene, 16);
  DestroySceneWidgetResources(scene);
  ReleaseImageBuffer(scene->image24D8);
  ReleaseTilemapCells(&scene->images[0]);
  ReleaseTilemapCells(&scene->images[1]);
  ReleaseTilemapCells(&scene->images[2]);
  ReleaseTilemapCells(&scene->images[3]);
  ReleaseTilemapCells(&scene->images[4]);
  ReleaseTilemapCells(&scene->images[5]);
  ((DispatchSlot9 *)&scene->vtable38)->method_9();
  if (scene->paletteHandle != 0) {
    FreeHeapLocked(scene->paletteHandle);
    scene->paletteHandle = 0;
  }
  if (scene->textureHandle != 0) {
    FreeHeapLocked(scene->textureHandle);
    scene->textureHandle = 0;
  }
  FreeMessageBank(((void *)gMessageBank), ARRANGE_MESSAGES_A);
  FreeMessageBank(((void *)gMessageBank), ARRANGE_MESSAGES_B);
  FreeMessageBank(((void *)gMessageBank), ARRANGE_MESSAGES_C);
}
