/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderAllMicrogameObjects itcm_01ffdb48_usa_idavirtual
#define CountActiveMicrogameObjects target_020313b4
#define GetMicrogameObjectSlotOrder target_02031618
#define DrawMicrogameObjectFrame target_01ffdbdc
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// The display's vtable up to DISPLAY_SLOT_SET_LAYER, which Display in
// wwdiy/microgame.h leaves unnamed.
struct LayerDisplay {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void setObjectLayer(int object, int layer);  // slot 11
};
extern "C" int CountActiveMicrogameObjects(u8 *game);
extern "C" signed char GetMicrogameObjectSlotOrder(u8 *game, int position);
extern "C" void DrawMicrogameObjectFrame(MicrogameRuntime *runtime, int object);

// Draws every object, then gives the display the drawing order: layer 0 for
// every object, then 1, 2, ... for the objects in the game's object order.
extern "C" void RenderAllMicrogameObjects(MicrogameRuntime *runtime)
{
  int object;
  int i;
  int position;
  LayerDisplay *display;
  int ordered;

  for ( object = 0; object < MICROGAME_OBJECTS; ++object )
    DrawMicrogameObjectFrame(runtime, object);
  for ( i = 0; i < MICROGAME_OBJECTS; ++i )
    ((LayerDisplay *)(runtime->display))->setObjectLayer(i, 0);
  for ( position = 0; position < CountActiveMicrogameObjects(runtime->game); ++position )
  {
    display = (LayerDisplay *)runtime->display;
    ordered = GetMicrogameObjectSlotOrder(runtime->game, position);
    display->setObjectLayer(ordered, position + 1);
  }
}
