/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEventScene main_0204d774_usa_cppvirtual
/* NAMES END */
#include "wwdiy/event_script.h"

/* The control's virtual methods up to slot 3, its update. */
struct ControlMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int update(...);
};

/* Task.frameTime (wwdiy/system.h) of the
 * scene's virtual base: the offset of the base is in the vtable, at -0xC. */
#define SCENE_FRAME_TIME(scene) \
    (*(unsigned int *)((unsigned char *)(scene) + *(int *)(*(int *)(scene) + -0xc) + 0x1c))

/* Virtual slot 5 of the tutorial stage: the frame update, passed on to the
 * scene's control. */
extern "C" void UpdateEventScene(EventScene *scene)
{
    ((ControlMethods *)&scene->base.control)->update(SCENE_FRAME_TIME(scene));
    return;
}
