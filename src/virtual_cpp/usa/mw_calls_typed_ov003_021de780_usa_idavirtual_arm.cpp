/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStudioScene ov003_021de780_usa_idavirtual
#define UpdateMessageWindow target_020437b0
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned int u32;

/* The scene's control (SceneBase.control): slot 3 updates it. */
struct StudioControl {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void update(u32 time);
};
extern "C" unsigned char UpdateMessageWindow(...);

/* The studio's frame update: scrolls the message window's text, then
 * updates the control with the virtual base's field +0x1C (probably the
 * frame time; the virtual base is found through vtable[-3]). */
extern "C" void  UpdateStudioScene(DiyStudio *studio)
{
  char *bytes = (char *)studio;
  UpdateMessageWindow(studio->base.messageWindow);
  ((StudioControl *)(bytes + 0x38))->update(*(u32 *)(bytes + *(u32 *)(*(u32 *)studio - 12) + STUDIO_VIRTUAL_BASE_TIME));
}
