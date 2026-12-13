/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStudioScene ov003_021de780_usa_cppvirtual
#define UpdateMessageWindow target_020437b0_a1
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The scene's control (SceneBase.control), as far as its vtable is used
 * here: slot 3 updates it with the frame time. */
struct StudioControl {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int update(...);
};
extern "C" u8 UpdateMessageWindow(void *window);

/* The studio's frame update: scrolls the message window's text, then
 * updates the control with the virtual base's field +0x1C (probably the
 * frame time; the virtual base is found through vtable[-3]). */
extern "C" void UpdateStudioScene(u8 *studio)

{
  UpdateMessageWindow(((DiyStudio *)studio)->base.messageWindow);
  ((StudioControl *)((studio + 0x38)))->update(*(u32 *)(studio + *(int *)(*(int *)studio + -0xc) + STUDIO_VIRTUAL_BASE_TIME));
  return;
}
