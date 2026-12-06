typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

struct Msg {
  u16 type;
  u16 pad;
  s32 arg;
  u8 pad2[0x1c];
  u8 result;
};

typedef void (*Handler)(void *, void *);

struct Listener {
  virtual void Notify(void *);
};
typedef void (Listener::*Callback)(void *);
struct Owner {
  u8 pad0[0x58];
  Listener *self; /* 0x58 */
  u8 pad1[0xa4 - 0x5c];
  Callback cb; /* 0xa4 */
};

struct Flags { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 rest : 4; };

struct Obj {
  u8 pad0[0x13f2];
  u8 rows; /* 0x13f2 */
  u8 pad1[2];
  u8 sel; /* 0x13f5 */
  u8 state[4]; /* 0x13f6 */
  s16 y; /* 0x13fa */
  s16 y2; /* 0x13fc */
};

extern "C" {
extern u8 target_020c21b0[];
extern u8 target_021a0a90[];
extern u8 target_021a0a78[];
extern u8 target_020c2218[];
extern s16 target_020b8104[];
extern u8 target_0219f010[];
void target_0200136c(void *);
void target_02044db0(void *);
void target_02045c94(void *);
void target_0200ea20(void *, int);
u32 target_02042fa0(s32, int);
void target_02045c58(void *);
int target_02045294(void *, int);
int target_020454a4(void *, int);
int target_020456c8(void *, int);
void target_0204585c(void *, void *, Msg *, int, int);
void target_02045a08(void *, int, int);
void target_02007a6c(void *, void *, int, int, int);
int target_0200eeec(void *);
int target_0200c4b8(int, int, int, int, int);
void target_02005ba4(void *, int);

void main_02044e04_usa_Function(u8 *obj, Msg *msg) {
  target_0200136c(target_020c21b0);
  switch (msg->type) {
  case 0:
    target_02044db0(obj);
    target_02045c94(obj);
    break;
  case 1:
    U8(obj, 0x1400) |= 0x10;
    target_0200ea20(obj + 0x7a8, 1);
    break;
  case 2:
    S32(obj, 0x13e8) = msg->arg & 0xff;
    break;
  case 3:
    U8(obj, 0x13f0) = msg->arg;
    break;
  case 4: {
    u32 r = target_02042fa0(S32(obj, 0x1394) + S32(obj, 0x13e4), 1);
    target_02045c58(obj);
    Obj *o = (Obj *)obj;
    o->y -= 2;
    u32 lim = o->rows * 8 - 0x10;
    if (r < lim)
      o->y = o->y + (s16)((lim - r) / 2);
    o->y2 = o->y;
    break;
  }
  case 5: {
    target_0200ea20(obj + 0x1a8, msg->arg != 0);
    if (((Flags *)(obj + 0x1c8))->b3) {
      target_02045294(obj, 1);
      target_020454a4(obj, 1);
      target_020456c8(obj, 1);
    } else {
      target_02045294(obj, 0);
      target_020454a4(obj, 0);
      target_020456c8(obj, 0);
    }
    break;
  }
  case 6:
    target_0204585c(obj, obj + 0x1a8, msg, 0, 0);
    break;
  case 7: {
    Obj *o = (Obj *)obj;
    o->state[o->sel] &= ~1;
    target_02045a08(obj, o->sel, o->state[o->sel]);
    {
      s32 a = msg->arg;
      o->sel = a;
      target_02045a08(obj, a & 0xff, o->state[a & 0xff]);
    }
    target_02045c58(obj);
    target_02007a6c(target_021a0a90, target_020c2218, 0x190, (U8(obj, 0x13f5) << 5) + 0x10, 0xe);
    target_02007a6c(target_021a0a78, target_020c2218, 0x190, (U8(obj, 0x13f5) << 5) + 0x10, 0xe);
    break;
  }
  case 8:
    if (target_02045294(obj, msg->arg & 0xff))
      msg->result = 1;
    if (target_020454a4(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 9:
    if (target_02045294(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 10:
    target_0204585c(obj, obj + 0x280, msg, 0x80, 0x60);
    break;
  case 11:
    if (target_020454a4(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 12:
    target_0204585c(obj, obj + 0x3f0, msg, 0x80, 0x60);
    break;
  case 13:
    if (target_020456c8(obj, msg->arg & 0xff))
      msg->result = 1;
    break;
  case 15: {
    int v = target_0200c4b8(target_0200eeec(obj + 0x1a8), -0x50, 0x4a, -3, 9);
    target_0204585c(obj, obj + 0x560, msg, 0, (s16)v);
    break;
  }
  case 17: {
    int on = msg->arg != 0;
    target_0200ea20(obj + 0x918, on);
    target_0200ea20(obj + 0xa88, on);
    break;
  }
  case 18:
    if (S32(obj, 0x13dc) >= 0)
      S32(obj, 0x13e0) = S32(obj, 0x13dc) + 1;
    break;
  case 19:
  case 20:
  case 21: {
    Owner *w = (Owner *)obj;
    if (w->self == 0 || w->cb == 0)
      break;
    (w->self->*w->cb)(obj);
    break;
  }
  case 22:
    if ((u32)msg->arg < 9)
      target_02005ba4(obj + 0xc0, target_020b8104[msg->arg]);
    break;
  case 23:
    target_0219f010[0xd3] = msg->arg != 0;
    break;
  }
}
}
