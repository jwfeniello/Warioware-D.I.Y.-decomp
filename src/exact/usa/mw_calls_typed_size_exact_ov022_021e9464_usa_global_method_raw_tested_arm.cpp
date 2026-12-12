/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameSceneFrames ov022_021e9464_usa_global_method_raw
#define SetSpriteAnimationIndex target_0200aa2c
#define GetSpriteShapeSizeIndex target_02007eb0
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define LoadPaletteFromBuffer target_02007b0c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffectAlt target_02005bb0
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
#define InitTileBuffersAndTilemaps target_021eb314
#define LoadSceneResourceMemory target_0200b1c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Res { void *a; u16 *b; u32 c; };

extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" u32 LoadPaletteFromBuffer(...);
extern "C" u8 target_020c94f4[];
extern "C" Res target_021a0a6c[];
extern "C" u8 target_021ed7f0[];
extern "C" u8 target_021ed8d4[];
extern "C" u8 target_022180ac[];
extern "C" u8 target_0221a974[];
extern "C" void PlaySoundEffectAlt(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void LoadSceneResourceMemory(...);
extern "C" void SetControlVisibility(...);
extern "C" void AttachChildToVector_02010eb0(...);
extern "C" void SetSpriteAnimParams(...);
extern "C" void SetPrimarySceneFrame(...);
extern "C" void SetSecondarySceneFrame(...);
extern "C" void InitTileBuffersAndTilemaps(...);

struct Object_021a0b70 {
    void method_0200b1c0(s32, s32, s32, s32);
};
extern "C" Object_021a0b70 target_021a0b70;

struct Obj { u8 pad0[0x14]; s16 x; s16 y; u8 pad18[0xc8 - 0x18]; u8 sub[0x16c - 0xc8]; s16 h; u8 pad16e[2]; };
struct Big {
  u8 pad0[0x2704];
  u8 list[0x411c8 - 0x2704];
  u8 snd[0x422f4 - 0x411c8];
  s32 a0, a1;
  u8 pad422fc[0x42304 - 0x422fc];
  s32 b0, b1;
  u8 pad4230c[0x42d34 - 0x4230c];
  Obj g0[3];
  Obj g1[4];
  Obj g2[4];
  Obj g3;
  Obj g4;
  u8 flag;
  u8 pad43fe5[0x442d8 - 0x43fe5];
  Obj g5;
};
#define G32(o) (*(u32 *)(target_020c94f4 + (o)))

extern "C" void InitMicrogameSceneFrames(Big *S)
{
  int i;

  InitTileBuffersAndTilemaps(S);
  G32(0x118) = 2;
  G32(0x11c) = 0x16;
  G32(0x12c) = 0;
  G32(0x240) = 2;
  G32(0x244) = 0x16;
  G32(0x254) = 0;
  G32(0x64) = 0;
  G32(0x6c) = 1;
  G32(0x18c) = 0;
  G32(0x194) = 1;
  target_021a0b70.method_0200b1c0(0x10, (s32)target_022180ac, 0, 1);
  target_021a0b70.method_0200b1c0(0x20, (s32)target_0221a974, 0, 1);
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(0x14)], target_021ed7f0, 0);
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(0x24)], target_021ed7f0, 0);
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(0x18)], target_021ed8d4, 0);
  LoadPaletteFromBuffer(&target_021a0a6c[GetSpriteShapeSizeIndex(0x28)], target_021ed8d4, 0);
  Res *r;
  r = &target_021a0a6c[GetSpriteShapeSizeIndex(0x14)];
  *r->b = 0;
  r = &target_021a0a6c[GetSpriteShapeSizeIndex(0x24)];
  *r->b = 0;
  for (i = 0; i < 3; i++) {
    Obj *p = &S->g0[i];
    SetSpriteAnimParams(p, S->b0, S->b1, 0);
    S->g0[i].h = 0x28;
    SetSpriteAnimationIndex(p->sub, 2);
    S->g0[i].x = i * 0x17 + 0x69;
    S->g0[i].y = 0x28;
  }
  for (int j = 0; j < 4; j++) {
    Obj *p = &S->g1[j];
    SetSpriteAnimParams(&S->g1[j], S->b0, S->b1, 0);
    S->g1[j].h = 0x28;
    SetSpriteAnimationIndex(p->sub, 0xc);
  }
  for (i = 0; i < 4; i++) {
    SetSpriteAnimParams(&S->g2[i], S->a0, S->a1, 0);
    SetControlVisibility(&S->g2[i], 0);
  }
  SetSpriteAnimationIndex(S->g2[0].sub, 1);
  S->g2[0].h = 0x18;
  S->g2[0].x = 0x32;
  S->g2[0].y = 0x32;
  S->g2[1].h = 0x18;
  SetSpriteAnimationIndex(S->g2[1].sub, 1);
  S->g2[1].x = 0xaf;
  S->g2[1].y = 0x78;
  SetSpriteAnimationIndex(S->g2[2].sub, 1);
  S->g2[2].h = 0x28;
  S->g2[2].x = 0x20;
  S->g2[2].y = 0x28;
  SetSpriteAnimationIndex(S->g2[3].sub, 1);
  S->g2[3].h = 0x28;
  S->g2[3].x = 0xd2;
  S->g2[3].y = 0xa5;
  SetSpriteAnimParams(&S->g3, S->b0, S->b1, 0);
  S->g3.h = 0x28;
  SetSpriteAnimationIndex(S->g3.sub, 0x11);
  SetControlVisibility(&S->g3, 0);
  SetSpriteAnimParams(&S->g5, S->a0, S->a1, 0);
  S->g5.h = 0x18;
  SetSpriteAnimationIndex(S->g5.sub, 0xc);
  SetControlVisibility(&S->g5, 0);
  SetSpriteAnimParams(&S->g4, S->a0, S->a1, 0);
  S->g4.h = 0x18;
  SetControlVisibility(&S->g4, 0);
  for (i = 0; i < 3; i++)
    AttachChildToVector_02010eb0(S->list, &S->g0[i]);
  for (i = 0; i < 4; i++)
    AttachChildToVector_02010eb0(S->list, &S->g1[i]);
  for (i = 0; i < 4; i++)
    AttachChildToVector_02010eb0(S->list, &S->g2[i]);
  AttachChildToVector_02010eb0(S->list, &S->g3);
  AttachChildToVector_02010eb0(S->list, &S->g5);
  AttachChildToVector_02010eb0(S->list, &S->g4);
  S->flag = 0;
  SetPrimarySceneFrame(S, 0x3b);
  SetSecondarySceneFrame(S, 0x3e, 1, 0);
  PlaySoundEffectAlt(S->snd, 1);
}
