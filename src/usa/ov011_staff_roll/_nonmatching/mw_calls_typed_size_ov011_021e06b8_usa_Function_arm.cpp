/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupStaffSection ov011_021e06b8_usa_Function
#define SetControlVisibility target_0200ea20
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define gRandom target_01ffe200
#define SetSpriteAnimationIndex target_0200aa2c
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define GetMessageString target_0200c3cc
#define MemClear target_020b68d0
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define PositionStaffTargetSprites target_021e13f0
#define GetStaffCreatureAnimation target_021e1788
#define gStaffSections target_021e47a0
#define gFont target_021a0a38
#define gMessageBank target_021a2760
#define SetupStaffSection_data_021e5ba0 target_021e5ba0
#define SetupStaffSection_data_021e5b94 target_021e5b94
#define SetupStaffSection_data_021e5bb8 target_021e5bb8
#define SetupStaffSection_data_021e5bac target_021e5bac
#define SetupStaffSection_data_021e5b70 target_021e5b70
#define SetupStaffSection_data_021e5bc4 target_021e5bc4
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed int s32;

struct VObj;
typedef void (*VFunc)(VObj *, int);
struct VObj {
  u8 data[0x14];
  VFunc *vt;
};
struct Text {
  VObj *obj;
  u8 *font;
  s32 a;
  s32 b;
};
struct Pair {
  s8 x;
  s8 y;
};

extern "C" {
int GetSpriteTileNumber(void *);
void NNS_G2dCharCanvasInitForOBJ1D(VObj *, int, int, int, int);
int GetMessageString(void *, int);
void MemClear(Pair *, int);
void NNSi_G2dTextCanvasDrawText(Text *, int, int, int, int, int, Pair);
int RandomRangeInclusive_01ff80b4(void *, int, int);
void PositionStaffTargetSprites(void *, int, s32, s32);
void SetControlVisibility(void *, int);
int GetStaffCreatureAnimation(void *, s32);
void SetSpriteAnimationIndex(void *, int);

extern u8 gStaffSections[];
extern u8 gFont[];
extern u8 gMessageBank[];
extern u8 gRandom[];
extern u8 SetupStaffSection_data_021e5ba0[];
extern u8 SetupStaffSection_data_021e5b94[];
extern u8 SetupStaffSection_data_021e5bb8[];
extern u8 SetupStaffSection_data_021e5bac[];
extern u8 SetupStaffSection_data_021e5b70[];
extern u8 SetupStaffSection_data_021e5bc4[];
}

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define COUNT W(self, 0x14b64)
#define SPR(i) (self + 0x287c + (i) * 0x170)
#define ENT(i) (self + 0x1496c + (i) * 0x54)
#define TBL(i) W(info, 4 + (i) * 4)
#define PICK(t) ((u8 **)(t))[idx]

/* Starts section `which` of the credits: draws the name of each of its up to
 * six people into a sprite, picks one of three formations for that many at
 * random and gives each name its creature, its path and the touches it
 * takes. Half of the time, at random, every name stays 155 frames instead of
 * the formation's own times. */
extern "C" void SetupStaffSection(u8 *self, int which) {
  u8 *info = gStaffSections + which * 0x4c;
  COUNT = 0;
  for (int i = 0; i < 6; i++) {
    if (TBL(i) == -1) {
      continue;
    }
    COUNT++;
    int tile = GetSpriteTileNumber(SPR(i + 0xc) + 0xc8);
    VObj obj;
    NNS_G2dCharCanvasInitForOBJ1D(&obj, 0x6400000 + (tile << 7), 0x12, 2, 4);
    obj.vt[1](&obj, 0);
    Text text;
    text.obj = &obj;
    text.font = gFont;
    text.a = 0;
    text.b = 1;
    int str = GetMessageString(gMessageBank, TBL(i) + 0x3a0020);
    u8 *font = text.font;
    Pair p;
    MemClear(&p, 2);
    switch ((*(u8 **)(*(u8 **)font + 8))[7]) {
    case 0:
    case 7:
      p.x = 1;
      break;
    case 1:
    case 2:
      p.y = 1;
      break;
    case 3:
    case 4:
      p.x = -1;
      break;
    case 5:
    case 6:
      p.y = -1;
      break;
    }
    NNSi_G2dTextCanvasDrawText(&text, 0x40, 8, 2, 0x212, str, p);
  }

  int idx = RandomRangeInclusive_01ff80b4(gRandom, 0, 2);
  u8 *t = 0;
  switch (COUNT) {
  case 1: t = PICK(SetupStaffSection_data_021e5ba0); break;
  case 2: t = PICK(SetupStaffSection_data_021e5b94); break;
  case 3: t = PICK(SetupStaffSection_data_021e5bb8); break;
  case 4: t = PICK(SetupStaffSection_data_021e5bac); break;
  case 5: t = PICK(SetupStaffSection_data_021e5b70); break;
  case 6: t = PICK(SetupStaffSection_data_021e5bc4); break;
  }
  int flag = 0;
  if (RandomRangeInclusive_01ff80b4(gRandom, 0, 1) != 0) {
    flag = 1;
  }
  if (t != 0) {
    for (int i = 0; i < COUNT; i++) {
      u8 *e = ENT(i);
      u8 *r = t + i * 0x28;
      W(e, 0) = W(r, 0x24) == 0;
      W(e, 4) = 0;
      W(e, 0x1c) = W(r, 0) + W(r, 8);
      W(e, 0x24) = W(r, 0);
      W(e, 0x2c) = W(r, 0) + W(r, 0x10);
      W(e, 0x20) = W(r, 4) + W(r, 0xc);
      W(e, 0x28) = W(r, 4);
      W(e, 0x30) = W(r, 4) + W(r, 0x14);
      W(e, 8) = W(e, 0x1c);
      W(e, 0xc) = W(e, 0x20);
      W(e, 0x10) = 0;
      W(e, 0x14) = RandomRangeInclusive_01ff80b4(gRandom, 0, 0xffff);
      W(e, 0x18) = 0;
      W(e, 0x34) = W(r, 0x18);
      W(e, 0x38) = W(r, 0x1c);
      if (flag) {
        W(e, 0x3c) = 0x9b;
        W(e, 0x40) = 0;
      } else {
        W(e, 0x3c) = W(r, 0x20);
        W(e, 0x40) = W(r, 0x24);
      }
      if (COUNT == 1 && W(info, 0x1c + i * 4) != 6) {
        W(e, 0x44) = 5;
        W(e, 0x50) = 3;
      } else {
        W(e, 0x44) = W(info, 0x1c + i * 4);
        W(e, 0x50) = W(info, 0x34 + i * 4);
      }
    }
  }

  for (int i = 0; i < 6; i++) {
    u8 *e = ENT(i);
    if (i < COUNT) {
      PositionStaffTargetSprites(self, i, W(e, 8), W(e, 0xc));
      u8 *s = SPR(i);
      SetControlVisibility(s, 1);
      SetSpriteAnimationIndex(s + 0xc8, GetStaffCreatureAnimation(self, W(e, 0x44)));
      s = SPR(i + 6);
      SetControlVisibility(s, 1);
      SetSpriteAnimationIndex(s + 0xc8, 0x37);
      s = SPR(i + 0xc);
      SetControlVisibility(s, 1);
      u16 *h = (u16 *)(s + 0x164);
      *h = (*h & ~0xf000) | 0x6000;
    } else {
      SetControlVisibility(SPR(i), 0);
      SetControlVisibility(SPR(i + 6), 0);
      SetControlVisibility(SPR(i + 0xc), 0);
    }
  }
}
