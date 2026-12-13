/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtual08And0C main_02001490_usa_cppvirtual
/* NAMES END */

/* Two views of the object's vtable, one for each call, as in the matched
 * source. */
struct Slot2Methods {
    virtual void method_0();
    virtual void method_1();
    virtual int method_2(...);
};
struct Slot3Methods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};

/* Calls the object's virtual slots 2 and 3 (vtable offsets 0x08 and 0x0C)
 * in that order. What they do is not known. */
extern "C" void CallVirtual08And0C(unsigned char *object)
{
  ((Slot2Methods *)(object))->method_2();
  ((Slot3Methods *)(object))->method_3();
  return;
}
