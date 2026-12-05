typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern u8 target_020bfc00[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021cad24[];
void target_021e31d0(u8 *, int);
void target_0200ea20(u8 *, int);
void target_0200ef44(u8 *, int, int);
void target_02005be0(u8 *, int);
void target_0208c368(u8 *, int);
void target_0200ee2c(u8 *, int);
void target_0200e360(u8 *);
void target_0200604c(u8 *, int);
void target_02001c50(u8 *, int);
void target_021fd5b0(u8 *, int, int, int);
int target_02039dbc(void);
void target_02005b84(u8 *, int);
void target_021e8274(u8 *, int);
void target_02039864(u8 *);
void target_0200e4a4(u8 *);
void target_0200e460(u8 *);
void target_021fdb88(u8 *, int);
void target_0220044c(u8 *, int);
int target_02031458(u32, int, int);
void target_02200694(u8 *, int);
void target_021f7684(u8 *);
void target_021feafc(u8 *, int);
void target_021ffe5c(u8 *, int);
int target_0202d690(u8 *, int, int);
int target_021e389c(int, int, int);
void target_022008d0(u8 *, int);
void target_02201284(u8 *, int);
int target_0202dde8(u8 *);
int target_0202de40(u8 *);
int target_0202de9c(u8 *);
void target_02202038(u8 *, int);
void target_021f7470(u8 *);
void target_021fde10(u8 *, int);
void target_021fe0d0(u8 *, int);
void target_0220197c(u8 *, int);
void target_021f750c(u8 *);
void target_021f75ac(u8 *);
void target_021f73c0(u8 *);
void target_02201c10(u8 *, int);
void target_02201d1c(u8 *, int);
void target_02202c3c(u8 *, int);
}

#define W(o) (*(int *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define STATE W(0x2b730)
#define NEXT W(0x2b734)
#define COPY8(dst)                                                             \
  do {                                                                         \
    ((u32 *)(dst))[0] = ((u32 *)target_020bfc00)[0];                           \
    ((u32 *)(dst))[1] = ((u32 *)target_020bfc00)[1];                           \
  } while (0)
#define GO(st) (NEXT = (st), target_02001c50(self + 0x2b730, 0))
#define SET(st, fn)                                                            \
  do {                                                                         \
    GO(st);                                                                    \
    fn(self, 1);                                                               \
  } while (0)
#define SEL12(a, b) target_0202d690(self + 0x2b7a0 + W(0x2b7ec) * 12, a, b)
#define SEL8(a, b) target_0202d690(self + 0x2b770 + W(0x2b7e8) * 8, a, b)
#define PICK(r, n) target_021e389c(r, 0, n)
#define GLOBAL (*(u32 *)(target_021cad24 + 0xb2c))
#define SOUND(id)                                                              \
  do {                                                                         \
    if (target_02039dbc())                                                     \
      target_02005b84(self + 0x29e8, id);                                      \
  } while (0)

extern "C" void ov019_021edf18_usa_Function(u8 *self, u8 *obj) {
  if (STATE == 0x1d) {
    target_021e31d0(self, 0);
  } else {
    COPY8(obj + 0x5c);
    COPY8(obj + 0xb4);
    target_0200ea20(obj, 0);
    target_0200ef44(obj, 0, 0);
  }
  *(int *)(target_020c94f4 + 0x188) = 5;
  COPY8(self + 0xf3cc);
  COPY8(self + 0xf844);
  COPY8(self + 0x11044);
  target_0200ea20(self + 0x11c80, 0);
  target_02005be0(self + 0x29e0, 0);
  target_0208c368(self + 0x29e8, 0x7f);
  {
    int s = STATE;
    if (s == 0x1c || s == 0xc || s == 0x3f || s == 0x44) {
      target_0200ee2c(self + 0x41c8, 0);
      target_0200e360(self + 0x41c8);
    }
  }

  int r;
  switch (STATE) {
  case 1:
  case 0x40:
    if (STATE == 0x40)
      target_0200604c(target_020ca010, 0x1e);
    GO(0);
    target_021fd5b0(self, 1, 1, 0);
    SOUND(0x168);
    target_021e8274(self, 0);
    target_02039864(self);
    target_0200e4a4(self + 0x3a98);
    target_0200e4a4(self + 0x2ac8);
    target_0200ee2c(self + 0x2ac8, 1);
    target_0200e460(self + 0x2ac8);
    target_0200e4a4(self + 0x2c38);
    target_0200ee2c(self + 0x2c38, 1);
    target_0200e460(self + 0x2c38);
    return;
  case 3:
    if (B(0x2b7f0)) {
      GO(0);
      target_021fd5b0(self, 1, 1, 0);
      SOUND(0x168);
    } else {
      SET(1, target_021fdb88);
    }
    return;
  case 4:
    SET(3, target_0220044c);
    return;
  case 5:
    if (target_02031458(GLOBAL, W(0x2b768), W(0x2b7f4)) == 1)
      SET(3, target_0220044c);
    else
      SET(4, target_02200694);
    target_021f7684(self);
    return;
  case 6:
  case 10:
    SET(5, target_021feafc);
    return;
  case 7:
  case 8:
    SET(6, target_021feafc);
    return;
  case 9:
    SET(7, target_021feafc);
    return;
  case 11:
    SET(0xa, target_021ffe5c);
    return;
  case 12:
    r = PICK(SEL12(4, 3), 1);
    if (r == 0) {
      r = PICK(SEL12(7, 3), 1);
      if (r == 0)
        SET(8, target_022008d0);
      else if (r == 1)
        SET(9, target_02201284);
    } else if (r == 1) {
      SET(0xb, target_022008d0);
    }
    return;
  case 13:
    SET(1, target_021fdb88);
    return;
  case 14: {
    u8 *p = (u8 *)GLOBAL + 0xbb89 + W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78;
    r = target_0202dde8(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7e8) >= r) {
      SET(0x1c, target_02202038);
      target_021f7470(self);
      return;
    }
    if (b0 != 0 || W(0x2b76c) == 0)
      SET(1, target_021fdb88);
    else
      SET(0xd, target_021fde10);
    return;
  }
  case 15:
  case 16:
  case 18:
  case 23:
  case 25:
  case 27:
    SET(0xe, target_021fe0d0);
    return;
  case 17:
    SET(0x10, target_021feafc);
    return;
  case 19:
  case 20:
    SET(0x12, target_021feafc);
    return;
  case 21:
  case 22:
    r = PICK(SEL8(4, 2), 1);
    if (r == 0)
      GO(0x13);
    else if (r == 1)
      GO(0x14);
    target_021feafc(self, 1);
    return;
  case 24:
    SET(0x17, target_021ffe5c);
    return;
  case 26:
    SET(0x19, target_021feafc);
    return;
  case 28:
    switch (PICK(SEL8(0, 4), 6)) {
    case 1:
      SET(0xf, target_021feafc);
      break;
    case 2:
      SET(0x11, target_0220197c);
      break;
    case 3:
      r = PICK(SEL8(0x32, 2), 1);
      if (r == 0)
        SET(0x15, target_021ffe5c);
      else if (r == 1)
        SET(0x16, target_02201284);
      break;
    case 4:
      SET(0x18, target_021feafc);
      break;
    case 5:
      r = PICK(SEL8(4, 8), 1);
      if (r == 0)
        SET(0x1a, target_0220044c);
      else if (r == 1)
        SET(0x19, target_021feafc);
      break;
    case 6:
      SET(0x1b, target_021fe0d0);
      break;
    }
    return;
  case 29:
    SET(0x1c, target_02202038);
    SOUND(0x16c);
    return;
  case 30: {
    u8 *p = (u8 *)GLOBAL + 0xbb89 + W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78;
    r = target_0202de40(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7ec) >= r) {
      SET(0x3f, target_02202038);
      target_021f750c(self);
      target_021f75ac(self);
      return;
    }
    if (b0 != 0) {
      B(0x2b7f3) = 1;
      SET(0x1c, target_02202038);
      target_021f73c0(self);
      target_021f7470(self);
      SOUND(0x16c);
    } else {
      SET(0xd, target_021fde10);
    }
    return;
  }
  case 31:
  case 56:
  case 57:
  case 60:
  case 62:
    SET(0x1e, target_021fe0d0);
    return;
  case 32:
  case 41:
  case 48:
  case 49:
  case 53:
    SET(0x1f, target_021fe0d0);
    return;
  case 33:
    SET(0x20, target_021feafc);
    return;
  case 34:
  case 35:
    SET(0x21, target_021feafc);
    return;
  case 36:
    SET(0x23, target_021ffe5c);
    return;
  case 37:
    r = PICK(SEL12(8, 2), 1);
    if (r == 0) {
      SET(0x20, target_021feafc);
    } else if (r == 1) {
      r = PICK(SEL12(0xa, 2), 1);
      if (r == 0)
        SET(0x22, target_022008d0);
      else if (r == 1)
        SET(0x24, target_022008d0);
    }
    return;
  case 38:
  case 39:
    SET(0x25, target_021feafc);
    return;
  case 40:
    r = PICK(SEL12(0x24, 2), 2);
    if (r == 0)
      SET(0x27, target_02201c10);
    else if (r == 1)
      SET(0x25, target_021feafc);
    else if (r == 2)
      SET(0x26, target_022008d0);
    return;
  case 42:
  case 46:
    SET(0x29, target_021feafc);
    return;
  case 43:
  case 44:
    SET(0x2a, target_021feafc);
    return;
  case 45:
    SET(0x2b, target_021feafc);
    return;
  case 47:
    SET(0x2e, target_021ffe5c);
    return;
  case 50:
    SET(0x31, target_021fe0d0);
    return;
  case 51:
    SET(0x32, target_021feafc);
    return;
  case 52:
    SET(0x33, target_02201284);
    return;
  case 54:
    SET(0x35, target_021ffe5c);
    return;
  case 55:
    SET(0x36, target_022008d0);
    return;
  case 58:
    SET(0x39, target_021feafc);
    return;
  case 59:
    r = PICK(SEL12(4, 8), 1);
    if (r == 0)
      SET(0x3a, target_0220044c);
    else if (r == 1)
      SET(0x39, target_021feafc);
    return;
  case 61:
    SET(0x3c, target_021fe0d0);
    return;
  case 63:
    switch (PICK(SEL12(0, 4), 7)) {
    case 1:
      switch (PICK(SEL12(4, 4), 5)) {
      case 0:
        SET(0x28, target_02201d1c);
        break;
      case 1:
        SET(0x1f, target_021fe0d0);
        break;
      case 2:
        r = PICK(SEL12(8, 4), 1);
        if (r == 0) {
          r = PICK(SEL12(0xc, 3), 1);
          if (r == 0)
            SET(0x2c, target_022008d0);
          else if (r == 1)
            SET(0x2d, target_02201284);
        } else if (r == 1) {
          SET(0x2f, target_022008d0);
        }
        break;
      case 3:
        SET(0x30, target_021ffe5c);
        break;
      case 4:
        SET(0x34, target_02201d1c);
        break;
      case 5:
        SET(0x37, target_02201d1c);
        break;
      }
      break;
    case 2:
      SET(0x38, target_021feafc);
      break;
    case 3:
      SET(0x1e, target_021fe0d0);
      break;
    case 4:
      if (PICK(SEL12(4, 8), 2) != 0) {
        SET(0x39, target_021feafc);
      } else {
        u32 g = GLOBAL;
        r = PICK(SEL12(0xc, 8), 3);
        if (target_02031458(g, W(0x2b768), r) == 1)
          SET(0x3a, target_0220044c);
        else
          SET(0x3b, target_02200694);
      }
      break;
    case 5:
      SET(0x3d, target_021fe0d0);
      break;
    case 6:
      SET(0x3e, target_021fe0d0);
      break;
    }
    return;
  case 65:
    SET(0x40, target_02202c3c);
    return;
  case 66: {
    u8 *p = (u8 *)GLOBAL + 0xe5b9 + W(0x2b76c) * 6;
    r = target_0202de9c(p);
    u8 b0 = B(0x2b7f0);
    if ((b0 != 0 || B(0x2b7f1) != 0) && W(0x2b7e8) >= r)
      SET(0x44, target_02202038);
    else if (b0 != 0)
      SET(0x40, target_02202c3c);
    else
      SET(0x41, target_021fde10);
    return;
  }
  case 67:
    SET(0x42, target_021ffe5c);
    return;
  case 68:
    SET(0x43, target_021feafc);
    return;
  }
}
