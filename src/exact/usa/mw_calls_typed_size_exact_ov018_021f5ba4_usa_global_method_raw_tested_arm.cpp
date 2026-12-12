/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScoreBarBackgroundsAndNumbers ov018_021f5ba4_usa_global_method_raw
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern "C" u8 target_020c94f4[];
extern "C" void SetSpriteAnimationIndex(void *, s16);

struct Object_021a0b5c {
    void method_0200906c(s32, s32, s32, s32, void *, s32, s32);
};
extern "C" Object_021a0b5c target_021a0b5c;

struct Sprite {
  u8 pad0[0x14];
  s16 x;
  u8 pad16[0xc8 - 0x16];
  u8 label[0x170 - 0xc8];
};

static inline void setLabel(Sprite *sp, s16 v) {
  SetSpriteAnimationIndex(sp->label, v);
}

struct Panel {
  u8 pad0[0x2528];
  u8 canvas[0x13204 - 0x2528];
  Sprite sprites[64];
};

struct Digit {
  int value;
  int pos;
};

extern "C" void DrawScoreBarBackgroundsAndNumbers(Panel *s, int a, int b, int c, int d, int e, int pos) {
  Digit digits[2];
  Object_021a0b5c *obj = &target_021a0b5c;
  if (target_020c94f4[0x258] == 0) {
    if (a % 2 != 0)
      obj->method_0200906c(0, 6, 0x18, 0xf, s->canvas, 0x18, 6);
    else
      obj->method_0200906c(0, 6, 0x18, 0xf, s->canvas, 0, 6);
    if (pos < 0x20) {
      if (d % 2 != 0)
        obj->method_0200906c(0x18, 6, 0x18, 0xf, s->canvas, 0x18, 6);
      else
        obj->method_0200906c(0x18, 6, 0x18, 0xf, s->canvas, 0, 6);
      if (e % 2 != 0)
        obj->method_0200906c(0x30, 6, 0x10, 0xf, s->canvas, 0x18, 6);
      else
        obj->method_0200906c(0x30, 6, 0x10, 0xf, s->canvas, 0, 6);
    } else if (pos > 0x40) {
      if (c % 2 != 0)
        obj->method_0200906c(0x18, 6, 0x10, 0xf, s->canvas, 0x20, 6);
      else
        obj->method_0200906c(0x18, 6, 0x10, 0xf, s->canvas, 8, 6);
      if (b % 2 != 0)
        obj->method_0200906c(0x28, 6, 0x18, 0xf, s->canvas, 0x18, 6);
      else
        obj->method_0200906c(0x28, 6, 0x18, 0xf, s->canvas, 0, 6);
    } else {
      if (d % 2 != 0)
        obj->method_0200906c(0x18, 6, 0x10, 0xf, s->canvas, 0x18, 6);
      else
        obj->method_0200906c(0x18, 6, 0x10, 0xf, s->canvas, 0, 6);
      if (b % 2 != 0)
        obj->method_0200906c(0x28, 6, 0x18, 0xf, s->canvas, 0x18, 6);
      else
        obj->method_0200906c(0x28, 6, 0x18, 0xf, s->canvas, 0, 6);
    }
  }
  if (pos < -0xc) {
    digits[0].value = d;
    digits[0].pos = pos + 0xc0;
    digits[1].value = e;
    digits[1].pos = pos + 0x180;
  } else if (pos > 0xb4) {
    digits[0].value = a;
    digits[0].pos = pos;
    digits[1].value = b;
    digits[1].pos = pos - 0xc0;
  } else {
    digits[0].value = a;
    digits[0].pos = pos;
    digits[1].value = d;
    digits[1].pos = pos + 0xc0;
  }
  int i = 0;
  do {
    int p = digits[i].pos;
    s->sprites[i + 55].x = p;
    s->sprites[i + 57].x = p + 2;
    int v = digits[i].value;
    if (v % 2 != 0)
      setLabel(&s->sprites[i + 55], 0xe2);
    else
      setLabel(&s->sprites[i + 55], 0xe1);
    setLabel(&s->sprites[i + 57], (s16)(v * 2 + 0xb2));
    i++;
  } while (i < 2);
}
