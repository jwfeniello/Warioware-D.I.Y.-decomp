/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFactoryScene ov006_021deaa4_usa_embedded_dispatch
#define gLid target_021a2b3c
#define UpdateMessageWindow target_020437b0
#define UpdateMicPitchLevel target_02018410
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;

/* data_021a2b3c: probably input state; bit 1 of byte 5 restarts the
 * microphone test's settle time. */
extern "C" u8 gLid[];
extern "C" u8 UpdateMessageWindow(void *);
extern "C" void UpdateMicPitchLevel(FactoryMicInput *);

/* The scene control's virtual functions; slot 3 is its per-frame update. */
struct SceneControlMethods {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual int update(...);
};

/* The scene's per-frame update: counts micFrames, scrolls the message bar
 * text, updates the scene control with a value of the virtual base (the
 * word at +0x1C of the object whose offset vtable[-3] holds) and reads the
 * microphone. */
extern "C" void UpdateFactoryScene(FactoryScene *scene) {
  if (((unsigned)(gLid[5] << 0x1E) >> 0x1F) != 0) {
    scene->micFrames = 0;
  }
  scene->micFrames = scene->micFrames + 1;
  UpdateMessageWindow(scene->base.messageWindow);
  ((SceneControlMethods *)&scene->base.control)->update(
      *(int *)((u8 *)scene + ((int *)scene->base.vtable)[-3] + 0x1C));
  UpdateMicPitchLevel(&scene->micInput);
}
