typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021ecd00[];
extern Callback target_020bfc00;
extern u8 target_021a2d24[], target_021b5d24[], target_021a5d24[],
    target_021cad24[], target_021a2b66, target_020ca010[];
extern int target_021a2ca8, target_021a2c98;
void target_0202f1a8(u8 *, u8 *, int, int, u8 *),
    target_0200ee5c(u8 *, int, Callback), target_0200f274(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int);
}
struct SaveStore {
  u8 pad[0x3000];
  u8 original[0x10000], preview[0x15000];
  u8 gap[0xb2c];
  u8 *active;
};

extern "C" void ov012_021e534c_usa_OpenCreationRecordPreview(u8 *s) {
  u8 *preview = target_021b5d24;
  target_0202f1a8(preview, target_021a5d24, s[0x5ec8], target_021a2ca8 - 1,
                  s + 0x1e828);
  *(u8 *volatile *)(target_021cad24 + 0xb2c) = preview;
  target_021a2b66 = 0;
  target_021a2c98 = *(volatile int *)(&target_021a2ca8) - 1;
  target_0200ee5c(s + 0xcca4, 0, target_020bfc00);
  target_0200ee5c(s + 0xd05c, 0, target_020bfc00);
  target_0200f274(s + 56, 32);
  *(Callback *)(s + 0xec) = static_cast<Callback>(target_021ecd00[90]);
  target_02012198(s + 0x1e414, 2, 16, 1, 1);
  target_02005f8c(target_020ca010, 16);
}