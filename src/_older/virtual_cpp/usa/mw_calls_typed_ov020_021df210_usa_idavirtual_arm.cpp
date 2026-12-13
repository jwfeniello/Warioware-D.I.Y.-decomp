/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtualSlot3OnMember_021df210 ov020_021df210_usa_idavirtual
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The scene's control (the base class at +0x38); slot 3 is
 * CallVirtualSetupSequence in ov020's vtable. */
struct SceneControl {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void slot3(int value);
};

/* Scene vtable slot 5: calls slot 3 of the control with the virtual base's
 * field +0x1C (PLAY_VIRTUAL_BASE_TIME). */
extern "C" void CallVirtualSlot3OnMember_021df210(MicrogamePlay *play)
{
  ((SceneControl *)play->control)->slot3(
      *(int *)((unsigned char *)play + PLAY_VIRTUAL_BASE_OFFSET(play) + PLAY_VIRTUAL_BASE_TIME));
}
