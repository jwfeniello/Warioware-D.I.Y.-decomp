/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMicrogameBackground itcm_01ffae74_usa_call
#define MoveAllMicrogameObjects itcm_01ffc2a0_usa_call
#define SetMicrogameObjectPosAndUpdateOthers itcm_01ffd8f4_usa_call
#define MIi_DmaSetParams itcm_01ffe0c0_usa_call
#define UpdateMicrogameObjectMotion target_01ffc2e4
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define UpdateAttachedObjectPositions target_01ffd420
#define DrawMicrogameObjectFrame target_01ffdbdc
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/system.h"

extern "C" {
void UpdateMicrogameObjectMotion(MicrogameRuntime *runtime, int object);
void ApplyMicrogameObjectVelocity(MicrogameRuntime *runtime, int object);
void UpdateAttachedObjectPositions(MicrogameRuntime *runtime, int parent, unsigned char *visited);
void DrawMicrogameObjectFrame(MicrogameRuntime *runtime, int object);
int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int state);

/* Puts the microgame's background on the screen: the display's slot 9 gives
 * it to its BG (MicrogameDisplay.backgroundLayer). */
void DrawMicrogameBackground(MicrogameRuntime *runtime)
{
  runtime->display->slot9();
}

/* One tick of the objects' movement: first every object decides where it
 * heads, then all of them move. */
void MoveAllMicrogameObjects(MicrogameRuntime *runtime)
{
  int i;

  for (i = 0; i < MICROGAME_OBJECTS; ++i)
    UpdateMicrogameObjectMotion(runtime, i);
  for (i = 0; i < MICROGAME_OBJECTS; ++i)
    ApplyMicrogameObjectVelocity(runtime, i);
}

/* Puts an object at (x, y), 20.12, for the microgame editor: the objects
 * attached to it come along, and all the others are drawn again. The caller
 * draws the object itself. */
void SetMicrogameObjectPosAndUpdateOthers(MicrogameRuntime *runtime, int object, int x, int y)
{
  MicrogameObject *moved = &runtime->objects[object];
  int i;

  moved->x = x;
  moved->y = y;
  UpdateAttachedObjectPositions(runtime, object, 0);
  for (i = 0; i < MICROGAME_OBJECTS; ++i) {
    if (i != object)
      DrawMicrogameObjectFrame(runtime, i);
  }
}

/* NitroSDK: sets the three registers of a DMA channel with interrupts off,
 * which starts the transfer when `control` has the enable bit. It is in ITCM
 * so that the code is not fetched from main memory while the DMA runs. */
void MIi_DmaSetParams(int channel, unsigned int source, unsigned int dest, unsigned int control)
{
  int interrupts = OS_DisableInterrupts();
  DmaRegisters *dma = &DMA_REGISTERS[channel];

  dma->source = source;
  dma->destination = dest;
  dma->control = control;
  OS_RestoreInterrupts(interrupts);
}
}
