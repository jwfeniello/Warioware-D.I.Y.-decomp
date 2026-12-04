typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*CB)();
extern "C" {
extern CB target_020bfc00, target_02205fa0[];
extern int target_021a2b80;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02201bec(u8 *, int, int), target_021fff00(u8 *),
    target_0200ea20(u8 *, int), target_02201cac(u8 *, int, int),
    target_021f9d50(u8 *, int, int, int, int, CB, CB, CB, CB, CB, CB),
    target_021fc71c(u8 *, int, int);
}

extern "C" void ov005_021ef77c_usa_OpenTransferRecordDialog(u8 *s, int mode,
                                                            int b, int c) {
  target_02201bec(s, 1, 1);
  target_021f9d50(s, 0, mode, b, c, target_02205fa0[94], 0, 0, 0, 0, 0);
  target_021fc71c(s, target_0200c3cc(target_021a2760, 0x70001), 0);
}