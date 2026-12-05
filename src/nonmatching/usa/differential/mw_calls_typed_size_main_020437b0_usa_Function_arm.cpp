typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define FLAGS(p) U8(p, 0xcc)

struct ParseState {
  u16 code;
  u8 pad[0x22];
  u8 more;
  u8 pad2[3];
};

extern "C" {
extern u8 target_020c97d8[];
extern u8 target_020c975c[];
extern u8 target_021a0a38[];
int target_020059d8(void *);
void target_02005ba4(void *, int);
void target_02043b68(void *, int);
void target_02043a90(void *, int);
int target_02042ebc(void *, s8 *, void *, ParseState *, void *);
void target_0200b8a0();
void target_02043d28(void *);
void target_02043d08(void *);
void target_0200bf04(void *, int, int, int, s8 *, void *, int);
int target_0200b678(void *, int, s8 *, int);
void target_01ff87cc(void *, int, int);

void main_020437b0_usa_Function(u8 *obj) {
  int lim = U8(obj, 0xcd) != 0 ? 0x1e : 0x17;
  if (FLAGS(obj) & 1)
    return;
  if (target_020059d8(target_020c97d8) != 0 || (*(u32 *)(target_020c975c + 4) & 1)) {
    if (!(FLAGS(obj) & 8)) {
      FLAGS(obj) |= 0x10;
    } else {
      target_02005ba4(obj + 0xd0, 0x19);
      FLAGS(obj) &= ~8;
    }
  }
  u8 fl = FLAGS(obj);
  if (fl & 8) {
    FLAGS(obj) = fl & ~0x10;
    return;
  }
  if (S32(obj, 0xbc) >= 0) {
    if (--S32(obj, 0xbc) >= 0)
      return;
    if (!(FLAGS(obj) & 2))
      return;
    if (U8(obj, 0xc5) >= lim)
      return;
    target_02043b68(obj, U8(obj, 0xc5));
    return;
  }
  if (fl & 2) {
    int c5 = U8(obj, 0xc5);
    if (c5 < lim - 2) {
      U8(obj, 0xc5) = c5 + 4;
      target_02043a90(obj + 0xc5, (u8)(lim - 2));
      target_02043b68(obj, U8(obj, 0xc5));
      return;
    }
    if (fl & 4)
      return;
    u8 *text = *(u8 **)(obj + 0x68);
    if (text == 0)
      return;
    s8 *cur = (s8 *)(text + S32(obj, 0xb8));
    if (cur == 0 || *cur == 0) {
      FLAGS(obj) |= 4;
      return;
    }
    struct { ParseState st; s8 buf[0x20]; } loc;
    ParseState &st = loc.st;
    s8 *buf = loc.buf;
    do {
      st.code = 0xffff;
      st.more = 0;
      S32(obj, 0xb8) += target_02042ebc(cur, buf, obj + 0xc6, &st, (void *)target_0200b8a0);
      switch (st.code) {
      case 0:
        target_02043d28(obj);
        break;
      case 1:
        FLAGS(obj) |= 8;
        break;
      }
    } while (st.more != 0);
    if (st.code != 0xffff)
      return;
    if (buf[0] == 0) {
      FLAGS(obj) |= 4;
      return;
    }
    if (buf[0] == 10)
      target_02043d08(obj);
    if (S16(obj, 0xca) >= 0x14)
      return;
    target_0200bf04(obj + 0x54, S16(obj, 0xc8) + 2, S16(obj, 0xca), U8(obj, 0xc6), buf,
                    (void *)target_0200b8a0, 0);
    S16(obj, 0xc8) += target_0200b678(target_021a0a38, 2, buf, 0);
    target_01ff87cc(obj, 0x26, 0x200);
    S32(obj, 0xc0) = U8(obj, 0xc4);
  } else {
    int c5 = U8(obj, 0xc5);
    if (c5 == 0)
      return;
    int n = c5 - 4;
    target_02043b68(obj, n > 0 ? n : -1);
    if (n < 0)
      n = 0;
    if (n > lim - 2)
      n = lim - 2;
    U8(obj, 0xc5) = n;
  }
}
}
