/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadKeyboard main_0203ac8c_usa_InitializeNameKeyboardLayout
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define AttachChildToVector_02010eb0 target_02010eb0
#define gKeyboardHandlers target_020c1b1c
#define gDmaQueue target_020c88a4
#define GetSpriteTileNumber target_0200aa84
#define GetGraphicsTileBase target_02008ac0
#define InitCanvasSurface target_01ff82f0
#define FlushAndDmaCopy target_02002b00
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define ReleaseKeyboardSprites target_0203b2e8
#define LoadTwoResources target_0200136c
#define LoadSceneCharResource target_0200aff0
#define SetKeyboardOffsetX target_0200f790
#define SetBgScrollYAlt target_0200f7c8
#define SetKeyboardOffsetY target_0200f7ac
#define SetControlVisibility target_0200ea20
#define DrawKeyboardKeys target_0203c1b8
#define LayoutKeyboard target_0203b250
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_020c1bc8[], target_020c1bd4[], target_020c1be0[],
    target_020c1be8[], gDmaQueue[];
extern MemberCallbackRecord gKeyboardHandlers[];
int LoadAndRegisterPaletteFile(u8 *, u8 *, int), LoadAndRegisterTextureFile(u8 *, u8 *, int),
    GetSpriteTileNumber(u8 *);
u8 *GetGraphicsTileBase(int);
void ReleaseKeyboardSprites(u8 *), LoadTwoResources(u8 *),
    LoadSceneCharResource(int, u8 *, int, int), SetSpriteAnimParams(u8 *, int, int, int),
    SetSpriteAnimationIndex(u8 *, short), AttachChildToVector_02010eb0(u8 *, u8 *),
    SetKeyboardOffsetX(u8 *, int), SetBgScrollYAlt(u8 *, int),
    SetKeyboardOffsetY(u8 *, int), SetControlVisibility(u8 *, int),
    InitCanvasSurface(u8 *, int, int),
    FlushAndDmaCopy(u8 *, u8 *, u8 *, int, int), DrawKeyboardKeys(u8 *),
    LayoutKeyboard(u8 *, int, int, int, int);
}
struct Key {
  u8 body[0x170];
};

extern "C" void LoadKeyboard(u8 *s, int bank,
                                                               int length,
                                                               int x, int y) {
  ReleaseKeyboardSprites(s);
  *(int *)(s + 0xb4d4) = 0;
  s[0xb624] = 0;
  s[0xb625] = 0;
  LoadTwoResources(target_020c1bc8);
  LoadSceneCharResource(16, target_020c1bd4, bank * 128, 0);
  *(int *)(s + 0xd8) = LoadAndRegisterPaletteFile(s + 0xe0, target_020c1be0, 0);
  *(int *)(s + 0xdc) = LoadAndRegisterTextureFile(s + 0xe4, target_020c1be8, 0);
  for (int i = 0; i < 65; i++) {
    u8 *row = s + 0x170 * i;
    SetSpriteAnimParams(((u8 *)((Key *)(s + 1760) + i)), *(int *)(s + 0xe0),
                    *(int *)(s + 0xe4), bank);
    SetSpriteAnimationIndex(((u8 *)((Key *)(s + 1760) + i)) + 0xc8, (short)(i + 22));
    *(short *)(row + 1780) = 44 + (i % 13) * 16;
    *(short *)(row + 1782) = 84 + (i / 13) * 16;
    *(short *)(row + 1786) = 8;
    *(short *)(row + 1788) = 8;
    row[0x79c] = i;
    *(u8 **)(row + 1848) = s;
    *(MemberCallbackRecord *)(row + 1868) = gKeyboardHandlers[6];
    AttachChildToVector_02010eb0(s, ((u8 *)((Key *)(s + 1760) + i)));
  }
  for (int i = 0; i < 3; i++) {
    u8 *key = (u8 *)((Key *)(s + 25680) + i);
    u8 *row = s + 0x170 * i;
    SetSpriteAnimParams(key, *(int *)(s + 0xe0), *(int *)(s + 0xe4), bank);
    *(short *)(row + 25700) = 21;
    *(short *)(row + 25702) = 91 + i * 16;
    *(short *)(row + 25706) = 12;
    *(short *)(((u8 *)s + 0x170 * i) + 25708) = 8;
    row[0x650c] = i;
    *(u8 **)(row + 25768) = s;
    *(MemberCallbackRecord *)(row + 25788) = gKeyboardHandlers[3];
    AttachChildToVector_02010eb0(s, key);
  }
  u8 *fieldBase = s + 0xe0;
  SetSpriteAnimParams(s + 30464, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  SetSpriteAnimationIndex(s + 30664, 18);
  *(short *)(s + 30490) = 12;
  *(short *)(s + 30492) = 8;
  *(u8 **)(s + 30552) = s;
  *(MemberCallbackRecord *)(s + 30572) = gKeyboardHandlers[2];
  AttachChildToVector_02010eb0(s, s + 30464);
  SetSpriteAnimParams(s + 44080, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  SetSpriteAnimationIndex(s + 44280, *(short *)(s + 0xb628));
  *(short *)(s + 44100) = 234;
  *(short *)(s + 44102) = 181;
  SetKeyboardOffsetX(s + 44080, 48);
  *(short *)(s + 44106) = 18;
  *(short *)(s + 44108) = 8;
  *(u8 **)(s + 44168) = s;
  *(MemberCallbackRecord *)(s + 44188) = gKeyboardHandlers[5];
  AttachChildToVector_02010eb0(s, s + 44080);
  SetSpriteAnimParams(s + 44448, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  SetSpriteAnimationIndex(s + 44648, *(short *)(s + 0xb62a));
  *(short *)(s + 44468) = 22;
  *(short *)(s + 44470) = 181;
  SetBgScrollYAlt(s + 44448, 48);
  *(short *)(s + 44474) = 18;
  *(short *)(s + 44476) = 8;
  *(u8 **)(s + 44536) = s;
  *(MemberCallbackRecord *)(s + 44556) = gKeyboardHandlers[4];
  AttachChildToVector_02010eb0(s, s + 44448);
  SetSpriteAnimParams(s + 44816, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  SetSpriteAnimationIndex(s + 45016, 20);
  *(short *)(s + 44836) = 128;
  *(short *)(s + 44838) = 181;
  SetKeyboardOffsetY(s + 44816, 48);
  *(short *)(s + 44842) = 24;
  *(short *)(s + 44844) = 8;
  *(u8 **)(s + 44904) = s;
  *(MemberCallbackRecord *)(s + 44924) = gKeyboardHandlers[0];
  SetControlVisibility(s + 44816, 0);
  AttachChildToVector_02010eb0(s, s + 44816);
  for (int i = 0; i < 36; i++) {
    u8 *key = (u8 *)((Key *)(s + 30832) + i);
    SetSpriteAnimParams(key, *(int *)(s + 0xe0), *(int *)(s + 0xe4), bank);
    SetSpriteAnimationIndex(key + 0xc8, (short)(87 + i));
    u8 *row = s + 0x170 * i;
    *(short *)(row + 30858) = 8;
    *(short *)(row + 30860) = 8;
    *(u8 **)(row + 30920) = s;
    *(MemberCallbackRecord *)(row + 30940) = gKeyboardHandlers[1];
    row[0x792c] = i;
    AttachChildToVector_02010eb0(s, key);
  }
  SetSpriteAnimParams(s + 45184, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  SetSpriteAnimationIndex(s + 45384, 9);
  *(short *)(s + 45204) = x + (*(int *)(s + 0xb4dc)) * 16;
  *(short *)(s + 45206) = y;
  AttachChildToVector_02010eb0(s, s + 45184);
  SetSpriteAnimParams(s + 45552, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  SetSpriteAnimationIndex(s + 45752, 6);
  SetSpriteAnimParams(s + 45920, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  SetSpriteAnimationIndex(s + 46120, 7);
  {
    int tile = GetSpriteTileNumber(s + 45752);
    InitCanvasSurface(s + 232, 2, 2);
    FlushAndDmaCopy(gDmaQueue, GetGraphicsTileBase(24) + tile * 128,
                    *(u8 **)(s + 236), 128, 1);
  }
  {
    int tile = GetSpriteTileNumber(s + 46120);
    InitCanvasSurface(s + 272, 2, 2);
    FlushAndDmaCopy(gDmaQueue, GetGraphicsTileBase(24) + tile * 128,
                    *(u8 **)(s + 276), 128, 1);
  }
  DrawKeyboardKeys(s);
  LayoutKeyboard(s, *(int *)(s + 0xb4d0), length, x, y);
}