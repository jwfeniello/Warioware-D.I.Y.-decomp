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
struct Cad { u8 pad[0xb2c]; u8 *rec; };
extern "C" {
extern Cad target_021cad24;
extern Action target_021ecd00[];
extern Callback target_020bfc00;
extern u8 target_021a2d24[], target_021b5d24[], target_021a5d24[],
    target_021a2b66, target_020ca010[];
extern int target_021a2ca8, target_021a2c98;
void target_0202f1a8(u8 *, u8 *, int, int, u8 *),
    target_0200ee5c(u8 *, int, Callback), target_0200f274(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int);
}
extern "C" {
void target_0202efe4(u8 *, u8 *, int, int),
    target_02037bd4(u8 *, u8 *, int, int, int), target_02011960(u8 *, int, int),
    target_020346e8(u8 *, int), target_0200aa2c(u8 *, int),
    target_021e904c(u8 *), target_021e9d74(u8 *, int),
    target_0200ea20(u8 *, int);
extern u8 target_0219f010[];
}

extern "C" void
ov012_021e5a18_usa_StartCreationRecordPreview(u8 *s, u8 *, int kind, int id) {
  u8 *r = target_021a2d24 + 0x13000;
  target_0202efe4(r, target_021a5d24, kind, id);
  target_021cad24.rec = r;
  target_021a2b66 = 0;
  target_021a2c98 = target_021a2ca8 - 1;
  target_0200f274(s + 56, 32);
  *(Callback *)(s + 0xec) = static_cast<Callback>(target_021ecd00[80]);
  target_02012198(s + 0x1e414, 2, 16, 1, 1);
  target_02005f8c(target_020ca010, 16);
}