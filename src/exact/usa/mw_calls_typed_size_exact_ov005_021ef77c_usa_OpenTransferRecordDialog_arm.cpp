typedef unsigned char u8;
struct Parent {
  int entry;
};
typedef void (Parent::*Callback)();
struct Derived : Parent {};
typedef void (Derived::*Callback2)();
extern "C" {
extern Callback target_020bfc00, target_02205fa0[];
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02201bec(u8 *, int, int),
    target_021f9d50(u8 *, int, int, int, int, Callback, Callback, Callback,
                    Callback, Callback2),
    target_021fc71c(u8 *, int, int);
}

extern "C" void ov005_021ef77c_usa_OpenTransferRecordDialog(u8 *s, int mode,
                                                            int b, int c) {
  target_02201bec(s, 1, 1);
  target_021f9d50(s, 0, mode, b, c, target_02205fa0[94], target_020bfc00, target_020bfc00, target_020bfc00, target_020bfc00);
  target_021fc71c(s, target_0200c3cc(target_021a2760, 0x70001), 0);
}
