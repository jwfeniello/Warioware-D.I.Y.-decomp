/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSceneControls_021de968 ov028_021de968_usa_cppvirtual
/* NAMES END */
#include "wwdiy/comic_player.h"

/* The scene control's virtual functions; only slot 8 is called here. */
struct SceneControlMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual int method_8(...);
};

/* Scene virtual function: draws the scene's controls. */
extern "C" void DrawSceneControls_021de968(ComicPlayer *scene)

{
  ((SceneControlMethods *)&scene->base.control)->method_8();
  return;
}
