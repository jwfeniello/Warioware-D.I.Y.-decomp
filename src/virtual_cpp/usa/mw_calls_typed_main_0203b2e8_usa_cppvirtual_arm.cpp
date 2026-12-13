/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseKeyboardSprites main_0203b2e8_usa_cppvirtual
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* The keyboard's vtable (020c1b7c) as far as this uses it: slot 18 is
 * func_02011360, inherited from the widget list. */
struct KeyboardClass {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void method_14();
    virtual void method_15();
    virtual void method_16();
    virtual void method_17();
    virtual int method_18(...);
};
extern "C" void FreeHeapLocked(void *);

/* Calls the keyboard's virtual slot 18 (inherited; probably releases its
 * children) and frees the two sprite files (KB.NCER, KB.NANR) if loaded.
 * InitializeNameKeyboardLayout calls it first. */
extern "C" void ReleaseKeyboardSprites(Keyboard *keyboard)
{
  ((KeyboardClass *)keyboard)->method_18();
  if (keyboard->sprites.files[0] != 0) {
    FreeHeapLocked(keyboard->sprites.files[0]);
    keyboard->sprites.files[0] = 0;
  }
  if (keyboard->sprites.files[1] == 0) {
    return;
  }
  FreeHeapLocked(keyboard->sprites.files[1]);
  keyboard->sprites.files[1] = 0;
  return;
}
