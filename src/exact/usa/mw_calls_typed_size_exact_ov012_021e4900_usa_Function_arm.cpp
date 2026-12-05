typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Pair {
  u32 a;
  u32 b;
};

struct Receiver { u8 base[56]; };
struct Parent { int entry; };
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
int target_0203135c(void *);
int target_02031458(void *, int, int);
int target_02031200(void *, int, int);
void target_02011960(void *, int, int);
void target_0200e47c(void *);
void target_0200e4a4(void *);
int target_02031408(void *, int);
void target_02037bd4(void *, int, int, int, int);
void target_0200ee2c(void *, int);
void target_0200f084(void *, int, int, int, int);
void target_0200f274(void *, int);
void target_02005ba4(void *, int);
void target_02038ab8(void *, int, void *, int);
void target_02038514(void *, Callback, Callback);

extern u8 *target_021cb850;
extern s32 target_021a2c98;
extern u8 target_021b5d24[];
extern u8 target_021ecd00[];
extern Callback target_020bfc00;
}

#define W(o) (*(s32 *)(self + (o)))
#define E(o) (*(s32 *)(target_021ecd00 + (o)))
#define MARK(i) self[0x1e828 + (i)]
#define BAR (self + 0x8ce4)
#define OPEN(o)                 \
  do {                          \
    target_0200f274(self + 0x38, 8); \
    *(Callback *)(self + 0xec) = static_cast<Callback>(((Action *)target_021ecd00)[(o) / 8]); \
    self[0x58] |= 0x80;         \
  } while (0)

extern "C" void ov012_021e4900_usa_Function(u8 *self, int arg) {
  int any;
  int d;
  int i;
  int rem;
  int j;
  u8 **gp;
  any = 0;
  for (i = 0; i < 4; i++) {
    MARK(i) = 0;
  }
  rem = target_0203135c(target_021b5d24);
  gp = &target_021cb850;
  for (j = 0; j < 4; j++) {
    if (target_02031458(*gp, target_021a2c98, j) != 0) {
      d = rem - target_02031200(*gp, target_021a2c98, j);
      if (d >= 0) {
        rem = d;
        any = 1;
        MARK(j) = 1;
        target_02011960(BAR, 0, 0);
      }
    }
  }
  if (any) {
    target_0200e47c(BAR);
    target_02011960(BAR, 0, 0);
  } else {
    target_0200e4a4(BAR);
    target_02011960(BAR, 0, 2);
  }
  if (target_02031408(*gp, target_021a2c98) >= 2) {
    target_02037bd4(self, arg, 0, 1, 0);
    self[0xcb0] &= ~1;
    target_0200ee2c(self + 0xd05c, 0);
    target_0200f084(self + 0xd6f4, 8, 0, 8, 4);
    OPEN(0x380);
  } else if (any) {
    target_02037bd4(self, arg, 0, 1, 0);
    self[0xcb0] &= ~1;
    target_0200f084(self + 0xd6f4, 0x48, 0, 8, 4);
    target_0200ee2c(self + 0x625c, 0);
    OPEN(0x98);
  } else {
    for (int i = 0; i < 4; i++) {
      MARK(i) = 1;
    }
    target_02005ba4(self + 0x285c, 3);
    target_02038ab8(self, 0xa0002, self + 0x27f8, 0x260);
    target_02038514(self, target_020bfc00, static_cast<Callback>(((Action *)target_021ecd00)[0x180 / 8]));
  }
}
