typedef unsigned char u8;
typedef int s32;

struct Pair {
  s32 x, y;
};

extern "C" {
extern u8 target_02204fa0[];
extern u8 *target_021a2b90;
extern Pair target_02205090, target_02205088, target_02205068, target_020bfc00;
extern u8 target_021a2760[];
int target_021fc1d8(u8 *);
u8 *target_020263b8(void);
int target_02202b90(u8 *);
int target_02202b54(u8 *);
int target_02026544(u8 *);
int target_022004ac(u8 *, int, int);
int target_020264d8(u8 *);
void target_02200164(u8 *, Pair);
void target_02200344(u8 *, Pair);
void target_02020b98(void *);
void target_021e0bbc(void *);
void target_020263f0(u8 *, void *, u8 *, u8 *, int, int);
void target_0202646c(u8 *);
void target_0202647c(u8 *, int);
int target_0202655c(u8 *);
int target_02026568(u8 *);
int target_02026574(u8 *);
u8 *target_0200c3cc(void *, int);
void target_021fcb2c(u8 *, u8 *, u8 *, u8 *);
void target_02038514(u8 *, Pair, Pair);
void target_02038290(u8 *, int, Pair, Pair, Pair, Pair, Pair, Pair);
int target_021ea9f4(u8 *);
void target_020386ec(u8 *, u8 *, Pair);
void target_021fc004(u8 *, int, Pair);
void target_02005ba4(void *, int);
int target_021fc5f8(u8 *, int);
void target_02026584(u8 *, int);
int target_02026504(u8 *);
int target_02200328(int);
int target_0202649c(u8 *);
int target_0202644c(u8 *);
// Wrapper tail-calls 0x0202178c; the comparer treats r2 as read, and retail
// leaves 0 there (the null callback's second word), so pass it explicitly.
void target_02026418(u8 *, int, int);
int target_0202648c(u8 *);
void target_022003f0(u8 *);
}

typedef void (*Fn)(u8 *);

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_02204fa0 + (o)))
#define D target_021a2b90
#define DW(o) (*(s32 *)(D + (o)))
#define POS(p, o) ((p).x = G(o), (p).y = G((o) + 4) - 0x70)
#define SET(a, b) ((a).x = (b).x, (a).y = (b).y)
#define TEXT(id) target_0200c3cc(target_021a2760, (id))

extern "C" void ov005_02200870_usa_Function(u8 *self) {
  u8 *net;
  int msg, st, r, go;
  Pair cb, p, q;
  if (target_021fc1d8(self) == 0)
    return;
  net = target_020263b8();
  if (target_02202b90(self) == 0) {
    if (target_02202b54(self) != 0 && target_02026544(net) != 0 &&
        target_022004ac(self, 0, 0) != 0) {
      POS(p, 0xf8);
      W(0x158) = p.x;
      W(0x15c) = p.y;
    }
    return;
  }
  if (DW(4) != 3 && target_02026544(net) == 0) {
    if (target_020264d8(net) != 0) {
      target_02200164(self, target_02205090);
      return;
    }
    if (D[0] != 0) {
      target_02200344(self, target_02205088);
      return;
    }
  }
  st = DW(4);
  if (st == 0) {
    u8 buf[0x70];
    target_02020b98(buf);
    target_021e0bbc(buf);
    target_020263f0(net, buf, D + 0x1c, D + 0x8c, 0x32, 0);
    target_0202646c(net);
    DW(4) = 3;
    return;
  }
  if (st == 1 || st == 2) {
    target_0202647c(net, st == 2);
    DW(4) = 3;
    return;
  }
  msg = 0;
  if (target_02026544(net) != 0) {
    if (target_0202655c(net) == 1)
      msg = target_02026568(net) + 0x70051;
    else if (target_0202655c(net) == 3)
      msg = 0x7006e;
    switch (target_02026574(net)) {
    case 0:
      target_021fcb2c(self, TEXT(msg), self + 0x28610, self + 0x28b4c);
      POS(p, 0xe0);
      target_02038514(self, p, target_020bfc00);
      break;
    case 1:
      target_021fcb2c(self, TEXT(msg), self + 0x28610, self + 0x28b4c);
      POS(p, 0x418);
      POS(q, 0xd0);
      target_02038290(self, 0, p, q, target_020bfc00, target_020bfc00,
                      target_020bfc00, target_020bfc00);
      break;
    case 2:
      if (target_0202655c(net) == 1) {
        u8 *dst = target_021ea9f4(self) != 0 ? self + 0x263c8 : self + 0x26258;
        target_021fcb2c(self, TEXT(msg), dst, self + 0x28b4c);
        target_020386ec(self,
                        target_021ea9f4(self) != 0 ? self + 0x263c8
                                                   : self + 0x26258,
                        target_020bfc00);
        POS(p, 0xb0);
        target_021fc004(self, 1, p);
        W(0x2534) = 0;
        target_02005ba4(self + 0x4bb80, 0x26);
      } else if (target_0202655c(net) == 2) {
        if (target_021fc5f8(self, 0) == 2) {
          target_02026584(net, 3);
          POS(p, 0x3e8);
          target_021fc004(self, 1, p);
        }
      }
      break;
    }
    return;
  }
  SET(cb, target_020bfc00);
  W(0x2534) = 0;
  go = 0;
  if (target_02200328(target_02026504(net)) != 0) {
    target_02200164(self, target_020bfc00);
    return;
  }
  if (target_0202649c(net) != 0 && target_0202644c(net) == 0) {
    r = target_021fc5f8(self, 0);
    if (r == 0)
      return;
    if (r == 2) {
      if (target_020264d8(net) != 0) {
        target_02200164(self, target_02205068);
        return;
      }
      target_02026418(net, 0, 0);
      go = 1;
      SET(cb, *(Pair *)(D + 0x14));
    }
  }
  if (target_0202648c(net) != 0 && target_0202644c(net) == 0) {
    go = 1;
    SET(cb, *(Pair *)(D + 0xc));
  }
  if (go == 0)
    return;
  if (target_020264d8(net) != 0)
    target_022003f0(self);
  target_021fc004(self, 0, target_020bfc00);
  B(0x264c) &= ~0x80;
  if (cb.x != 0) {
    u8 *t = self + (cb.y >> 1);
    Fn f;
    if (cb.y & 1)
      f = *(Fn *)(*(u8 **)t + cb.x);
    else
      f = (Fn)cb.x;
    f(t);
  }
}
