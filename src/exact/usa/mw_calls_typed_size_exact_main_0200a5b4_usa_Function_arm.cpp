/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildSpriteOamEntries main_0200a5b4_usa_Function
#define NNS_G2dMakeCellToOams target_02089b5c
#define GetResourceSize target_02009ee8
#define NNS_G2dEntryOamManagerAffine target_02088d2c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" int GetResourceSize(u8 *);
extern "C" int NNS_G2dEntryOamManagerAffine(u8 *, u8 *);
extern "C" int NNS_G2dMakeCellToOams(u32 *, int, int, void *, void *, int, int);
extern "C" u8 target_021a0b70[];

struct Oam {
  u32 y : 8;
  u32 r0 : 2;
  u32 mode : 2;
  u32 r1 : 18;
  u32 shape : 2;
  u32 name : 10;
  u32 prio : 2;
  u32 pal : 4;
  u32 r2 : 16;
};
struct Ofs9c {
  u16 name : 10;
  u16 prio : 2;
  u16 pal : 4;
};
struct Ofs9e {
  u16 shape : 2;
  u16 mode : 2;
};
struct F17 {
  u8 f0 : 1;
  u8 f1 : 1;
};

#define O9C (*(Ofs9c *)(self + 0x9c))
#define O9E (*(Ofs9e *)(self + 0x9e))
#define F (*(F17 *)(self + 0x17))

#define ADJUST(self, e)          \
  do {                           \
    (e)->name += O9C.name;       \
    (e)->prio += O9C.prio;       \
    (e)->pal += O9C.pal;         \
    (e)->shape += O9E.shape;     \
    (e)->mode += O9E.mode;       \
  } while (0)

extern "C" int BuildSpriteOamEntries(u8 *self, u32 flags, Oam *buf) {
  int h = I32(self, 0x1c);
  if (h != 0 && S16(self, 0x78) < 0)
    return 0;
  if (h == 0 && S16(self, 0) < 0)
    return 0;
  int off = ((flags & 0x10) == 0 ? 1 : 0) * 0x1c;
  u8 *tbl = target_021a0b70;
  int r6 = GetResourceSize(self);
  if (F.f0) {
    int x = I32(self, 4);
    if (!(x > -0x80000 && x < 0x180000))
      return 0;
    int y = I32(self, 8);
    if (!(y > -0x20000 && y < 0xe0000))
      return 0;
    int m = NNS_G2dEntryOamManagerAffine(tbl + off, self + 0x8c);
    int n = NNS_G2dMakeCellToOams((u32 *)buf, 0x80, r6, self + 0x7c, self + 4, m, F.f1);
    if (n == 0xffff)
      return 0;
    for (int i = n - 1; i >= 0; i--) {
      Oam *e = buf + i;
      ADJUST(self, e);
    }
    return n;
  } else {
    int x = I32(self, 4);
    if (!(x > -0x80000 && x < 0x180000))
      return 0;
    int vec[2];
    vec[0] = *(u32 *)(self + 4);
    vec[1] = 0;
    int n = NNS_G2dMakeCellToOams((u32 *)buf, 0x80, r6, 0, vec, 0, 0);
    if (n == 0xffff)
      return 0;
    for (int i = n - 1; i >= 0; i--) {
      Oam *e = buf + i;
      int v = (s8)e->y + (I32(self, 8) >> 12);
      if (v > -0x40 && v < 0xc0) {
        ADJUST(self, e);
        e->y = v;
      }
    }
    return n;
  }
}
