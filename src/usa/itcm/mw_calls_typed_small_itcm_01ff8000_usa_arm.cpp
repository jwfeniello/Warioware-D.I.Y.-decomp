/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameRandom itcm_01ff8000_usa_call
#define SetRandomSequence itcm_01ff8178_usa_body
#define ConstructImageBufferBase itcm_01ff818c_usa_body
#define ConstructImageBuffer itcm_01ff81c4_usa_call
#define DestructImageBuffer itcm_01ff81fc_usa_call
#define ReleaseImageBuffer itcm_01ff8364_usa_call
#define CpuCopyCanvasRangeToVram itcm_01ff8954_usa_call
#define ConstructMicrogameObject itcm_01ff90cc_usa_call
#define DestructMicrogameObject itcm_01ff90e0_usa_call
#define DestructMicrogameRuntime itcm_01ff9ca0_usa_call
#define PauseMicrogame itcm_01ff9e08_usa_call
#define ResumeMicrogame itcm_01ff9e28_usa_call
#define gCanvasSurfaceVtable target_020bffcc
#define FreeHeapLocked target_0200274c
#define GetGraphicsTileBase target_02008ac0
#define MIi_CpuCopyFast target_020955c4
#define SeedMicrogameRandomState target_01ff813c
#define ResetMicrogameObjectState target_01ff90e4
#define __cxa_vec_cleanup target_020b6020
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;

extern "C" {
void SeedMicrogameRandomState(RandomState *random, u32 seed);
void ResetMicrogameObjectState(MicrogameObject *object);
void FreeHeapLocked(void *block);
int GetGraphicsTileBase(int target);
void MIi_CpuCopyFast(int source, int dest, int size);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)(MicrogameObject *));
void target_01ff90e0(MicrogameObject *object);   /* DestructMicrogameObject, below */
extern void *gCanvasSurfaceVtable[];                  /* the vtable of the canvas surfaces */

/* Constructor of the random generator of a microgame: seeded, with no fixed
 * sequence. */
RandomState *ConstructMicrogameRandom(RandomState *random, u32 seed)
{
  SeedMicrogameRandomState(random, seed);
  random->sequence = 0;
  random->count = 0;
  random->index = 0;
  return random;
}

/* Makes the generator give the `count` values of `sequence`, again and again,
 * instead of random ones; null ends that. The editor uses it to show the same
 * preview in a lesson every time. */
void SetRandomSequence(RandomState *random, u32 *sequence, int count)
{
  random->sequence = sequence;
  random->count = count;
  random->index = 0;
}

/* Constructor of a canvas surface (C++ class CChr by its type info): no pixels
 * yet, 4 bits a pixel. There are two copies, as for every C++ constructor:
 * this one builds the surface inside a larger class (main 0x02012a98). */
void ConstructImageBufferBase(CanvasSurface *surface)
{
  surface->vtable = gCanvasSurfaceVtable;
  surface->pixels = 0;
  surface->widthTiles = 0;
  surface->heightTiles = 0;
  surface->size = 0;
  surface->format = CANVAS_4BPP;
  surface->clipLeft = 0;
  surface->clipTop = 0;
  surface->clipRight = 0;
  surface->clipBottom = 0;
}

/* This one builds a surface of its own. */
void ConstructImageBuffer(CanvasSurface *surface)
{
  surface->vtable = gCanvasSurfaceVtable;
  surface->pixels = 0;
  surface->widthTiles = 0;
  surface->heightTiles = 0;
  surface->size = 0;
  surface->format = CANVAS_4BPP;
  surface->clipLeft = 0;
  surface->clipTop = 0;
  surface->clipRight = 0;
  surface->clipBottom = 0;
}

/* Its destructor: frees the pixels. */
CanvasSurface *DestructImageBuffer(CanvasSurface *surface)
{
  surface->vtable = gCanvasSurfaceVtable;
  if (surface->pixels != 0) {
    FreeHeapLocked(surface->pixels);
    surface->pixels = 0;
  }
  return surface;
}

/* Frees the pixels and makes the surface empty; it can be set up again with
 * InitCanvasSurface. */
void ReleaseImageBuffer(CanvasSurface *surface)
{
  if (surface->pixels != 0) {
    FreeHeapLocked(surface->pixels);
    surface->pixels = 0;
  }
  surface->size = 0;
  surface->widthTiles = 0;
  surface->heightTiles = 0;
}

/* Copies `size` bytes from byte `offset` of the surface to the VRAM of each
 * engine in `target`, at `vramOffset`. The CPU does it, at once; compare
 * FlushCopyCanvasToVram and QueueCanvasToVramDmaCopy. */
void CpuCopyCanvasRangeToVram(CanvasSurface *surface, int target, int offset, int vramOffset, int size)
{
  int pixels = (int)surface->pixels;   /* an address, as the copy routines take them */

  if (pixels != 0) {
    if (target & GRAPHICS_MAIN_ENGINE)
      MIi_CpuCopyFast(offset + pixels, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_SUB_ENGINE), size);
    if (target & GRAPHICS_SUB_ENGINE)
      MIi_CpuCopyFast(offset + pixels, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_MAIN_ENGINE), size);
  }
}

/* Constructor of a running microgame's object. */
MicrogameObject *ConstructMicrogameObject(MicrogameObject *object)
{
  ResetMicrogameObjectState(object);
  return object;
}

/* The destructor: nothing to do. */
void DestructMicrogameObject(MicrogameObject *object)
{
}

/* Destructor of a running microgame. */
MicrogameRuntime *DestructMicrogameRuntime(MicrogameRuntime *runtime)
{
  __cxa_vec_cleanup(runtime->objects, MICROGAME_OBJECTS, sizeof(MicrogameObject), target_01ff90e0);
  return runtime;
}

/* Stops the microgame, and its display's sounds and effects, for a while. */
void PauseMicrogame(MicrogameRuntime *runtime)
{
  runtime->paused = 1;
  runtime->display->slot5();       /* DISPLAY_SLOT_PAUSE */
}

/* Lets it go on. */
void ResumeMicrogame(MicrogameRuntime *runtime)
{
  runtime->paused = 0;
  runtime->display->slot6();       /* DISPLAY_SLOT_RESUME */
}
}
