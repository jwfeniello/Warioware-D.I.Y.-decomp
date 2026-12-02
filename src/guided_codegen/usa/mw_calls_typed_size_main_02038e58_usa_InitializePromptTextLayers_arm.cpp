#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct ScenePrimary {
  u8 bytes[56];
};
struct Receiver {
  u8 active;
};
struct Scene : ScenePrimary, Receiver {};
struct Flags {
  u8 active : 1;
};
struct Canvas {
  u8 data[20];
  void (**methods)(Canvas *, int);
};
extern "C" {
extern u8 target_020c1a88[], target_020c1ae4[], target_021a0ad0[],
    target_021a0b48[], target_021a0b34[], target_020c94f4[], target_021a0a38[];
extern MemberCallbackRecord target_020c1478[];
void target_0200136c(u8 *), target_01ff82f0(u8 *, int, int),
    target_020088e0(int, u8 *, int, int), target_02008e20(u8 *, int),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_02009770(u8 *, int, int, int, int, int),
    target_0208b098(Canvas *, u8 *, int, int, int),
    target_0203734c(u8 *, Canvas *, u8 *, int, int),
    target_01ff87cc(u8 *, int, int), target_0200f084(u8 *, int, int, int, int),
    target_02010eb0(u8 *, u8 *);
}

extern "C" void main_02038e58_usa_InitializePromptTextLayers(u8 *s, int message,
                                                             u8 alternate,
                                                             int attach) {
  target_0200136c(target_020c1a88);
  s[0x23e5] = alternate;
  target_01ff82f0(s + 0x233c, 27, 3);
  target_01ff82f0(s + 0x2364, 27, 3);
  target_020088e0(38, target_020c1ae4, 0, 0);
  target_021a0ad0[136] = 1;
  target_02008e20(target_021a0b48, 0);
  target_0200906c(target_021a0b48, 0, 20, 32, 4, s + 0x238c, 0,
                  ((s[0x23e5] != 0) << 2));
  target_02009770(target_021a0b48, 4, 21, 53264, 27, 3);
  target_021a0ad0[116] = 1;
  target_02008e20(target_021a0b34, 0);
  target_0200906c(target_021a0b34, 0, 20, 32, 4, s + 0x238c, 0, 8);
  target_02009770(target_021a0b34, 4, 21, 53360, 27, 3);
  *(int *)(target_020c94f4 + 0x1e4) = -2;
  *(int *)(target_020c94f4 + 0x1ec) = -2;
  *(short *)(s + 0xe28) = 2;
  *(short *)(s + 0xe2a) = 32;
  *(u8 **)(s + 0xe6c) = (u8 *)static_cast<Receiver *>((Scene *)s);
  *(MemberCallbackRecord *)(s + 0xe70) = target_020c1478[12];
  MemberCallbackRecord cb0 = target_020c1478[13];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 3768) = cb0;
  MemberCallbackRecord cb1 = target_020c1478[2];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 3784) = cb1;
  target_0208b098((Canvas *)(s + 0x23a0), *(u8 **)(s + 0x2340), 27, 3, 4);
  target_0203734c(s + 0x23b8, (Canvas *)(s + 0x23a0), target_021a0a38, 0, 4);
  Canvas canvas;
  u8 text[16];
  target_0208b098(&canvas, *(u8 **)(s + 0x2340), 27, 3, 4);
  target_0203734c(text, &canvas, target_021a0a38, 0, 0);
  canvas.methods[1](&canvas, 1);
  *(int *)(s + 0x23d0) = message;
  target_01ff87cc(s + 0x233c, 38, 512);
  if (attach) {
    *(short *)(s + 0xd60) = 2;
    *(u8 **)(s + 0xda4) = (u8 *)static_cast<Receiver *>((Scene *)s);
    *(MemberCallbackRecord *)(s + 0xda8) = target_020c1478[24];
    target_0200f084(s + 0xd4c, 2, 32, 16, 1);
    ((Flags *)(s + 0xd78))->active = 1;
    target_02010eb0(s + 0x38, s + 0xd4c);
  }
  target_02010eb0(s + 0x38, s + 0xe14);
}
