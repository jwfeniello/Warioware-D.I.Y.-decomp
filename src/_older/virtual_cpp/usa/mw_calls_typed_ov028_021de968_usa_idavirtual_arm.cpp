/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021de968 ov028_021de968_usa_idavirtual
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
    virtual void method_8();
};

/* A scene virtual function: calls slot 8 of the scene control. A second
 * source of the same function as the _cppvirtual file. */
extern "C" void CallMember38Virtual08_021de968(ComicPlayer *scene)
{
  ((SceneControlMethods *)&scene->base.control)->method_8();
}
