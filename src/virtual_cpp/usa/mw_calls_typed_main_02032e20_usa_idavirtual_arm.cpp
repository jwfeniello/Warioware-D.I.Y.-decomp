/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchTouchToHandler main_02032e20_usa_idavirtual
#define GetTouchPosition target_020059b4
#define GetInputStateByte810 target_020059d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

// A control whose virtual slot 10 takes a touch point relative to the
// control's position (the u16 pair at 0x14).
struct TouchHandler {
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
    virtual int onTouch(int x, u32 y);  // slot 10
};
// data_020c97d8: the touch input (proposed gTouchInput).
extern "C" u8 target_020c97d8[];
// Nonzero while the stylus is down (byte 0x810 of the touch input).
extern "C" unsigned int GetInputStateByte810(...);
// The current touch point: x, then y.
extern "C" unsigned short * GetTouchPosition(...);

// Returns 0 when the stylus is up. Otherwise passes the touch point,
// relative to the control's position, to the control's slot 10 and
// returns its result.
extern "C" int  DispatchTouchToHandler(void *control)
{
  short left;
  unsigned short *point;
  short top;
  int x;
  unsigned short *point2;

  if ( GetInputStateByte810((unsigned int)((void *)target_020c97d8)) == 0 )
    return 0;
  left = *((u16 *)control + 10);   // 0x14
  point = GetTouchPosition(((void *)target_020c97d8));
  top = *((u16 *)control + 11);    // 0x16
  x = (short)(*point - left);
  point2 = GetTouchPosition(((void *)target_020c97d8));
  return ((TouchHandler *)(control))->onTouch(x, (short)(point2[1] - top));
}
