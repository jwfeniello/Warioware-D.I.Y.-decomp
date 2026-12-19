/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpCase main_02040a8c_usa_m2cvirtual
#define PlaceCase target_020423c8
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* CCase's virtual methods up to slot 19, Load (LoadCase). */
struct CaseMethods {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual int load(...);
};
/* Places the case by its kind (from tables). */
extern "C" void PlaceCase(CreationCase *box);

/* Sets a case up: the kind (if 0-2), then loads it (virtual slot 19),
 * then sets its BG layer and clip window and places it. */
extern "C" void SetUpCase(CreationCase *box, int layer, int clipWindow, int kind) {
    if ((kind >= 0) && (kind < 3)) {
        box->kind = kind;
    }
    ((CaseMethods *)(box))->load();
    box->layer = layer;
    box->clipWindow = clipWindow;
    PlaceCase(box);
}
