/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferPeerStatusPrompt ov005_021fd574_usa_Function
#define gMessageBank target_021a2760
#define GetTransferChannelMode target_0201dc78
#define ResetTransferPromptState target_021ff934
#define GetMessageString target_0200c3cc
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSceneText_02201974 target_02201974
#define InitializeTransferChannel target_021ff3b8
#define ConfigureTransferPrompt target_021fff34
#define GetTransferModeIndex target_021ff568
#define RequestChannelClose_0201de8c target_0201de8c
#define GetChannelPeerInfo target_0201dfa8
#define GetTransferStateByte target_0201dc54
#define MemClear target_020b68d0
#define CopyTilesWithDefault target_01ff87cc
#define SetTransferPromptEnabled target_02201bec
#define RefreshTransferPanelEntrySprites target_02201b00
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct Pair {
  s32 x, y;
};
struct Sprite {
  u8 pad[0x14];
  s16 x, y;
  u8 pad2[8];
  u8 low : 7, hidden : 1;
  u8 rest[0xc8 - 0x21];
  u8 label[0x170 - 0xc8];
};

extern "C" {
extern u8 *target_021a2b34;
extern u8 target_02204fa0[];
extern u8 gMessageBank[];
extern Pair target_022055f8;
void InitializeTransferChannel(u8 *);
int GetTransferChannelMode(u8 *);
void ConfigureTransferPrompt(u8 *, int, int, Pair);
void ResetTransferPromptState(u8 *);
int GetTransferModeIndex(u8 *);
void RequestChannelClose_0201de8c(u8 *, int);
u8 *GetChannelPeerInfo(u8 *, int);
int GetTransferStateByte(u8 *);
void MemClear(void *, int);
u8 *GetMessageString(void *, int);
void SetSpriteAnimationIndex(void *, int);
void DrawSceneText_02201974(u8 *, void *, int, int, int, int);
void CopyTilesWithDefault(void *, int, int);
void SetTransferPromptEnabled(u8 *, int, int);
void RefreshTransferPanelEntrySprites(u8 *, u8 *, Pair);
}

typedef void (*VFunc)(void *, int);

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))

extern "C" void DrawTransferPeerStatusPrompt(u8 *self) {
  int has, done, ok, hit, used;
  unsigned i;
  unsigned k;
  Sprite *spr;
  u8 *mgr;
  u8 *name;
  u8 *str;
  char buf[0x13];
  InitializeTransferChannel(self);
  has = **(u8 **)(self + 0x28e7c);
  mgr = target_021a2b34;
  done = 0;
  if (has != 0) {
    if (GetTransferChannelMode(mgr) == 1) {
      ConfigureTransferPrompt(self, 1, 0, *(Pair *)(target_02204fa0 + 0x600));
      done = 1;
    } else {
      ResetTransferPromptState(self);
    }
  }
  hit = 0;
  ((VFunc *)*(u8 **)(self + 0x28c14))[1](self + 0x28c00, 0);
  if (has != 0 && done == 0) {
    if (GetTransferChannelMode(mgr) != 0)
      ResetTransferPromptState(self);
    else if (mgr[0x23c4] == 0)
      RequestChannelClose_0201de8c(mgr, GetTransferModeIndex(self));
  }
  i = 0;
  ok = done == 0;
  for (; i < 3; i++) {
    if (has != 0 && ok != 0)
      name = GetChannelPeerInfo(mgr, i);
    else
      name = 0;
    used = 0;
    MemClear(buf, 0x13);
    str = GetMessageString(gMessageBank, 0x7009e);
    if (str != 0) {
      for (k = 0; k < 0x12; k++)
        buf[k] = str[k];
      buf[0x12] = 0;
    }
    spr = &((Sprite *)(self + 0x94ac))[i];
    if (name != 0 && has != 0 && done == 0 && GetTransferStateByte(mgr) == 0) {
      for (k = 0; k < 0x13; k++)
        buf[k] = name[k];
      buf[0x12] = 0;
      used = 1;
      SetSpriteAnimationIndex(spr->label, 0x6d);
    } else {
      SetSpriteAnimationIndex(spr->label, 0x6b);
      if (B(0x25a1) == 0 && i == W(0x25a4))
        hit = 1;
    }
    DrawSceneText_02201974(self, buf, spr->x, spr->y, 0x12, 1);
    spr->hidden = used == 0;
  }
  spr = &((Sprite *)(self + 0x94ac))[3];
  DrawSceneText_02201974(self, GetMessageString(gMessageBank, W(0x28e4c)), spr->x, spr->y, 0x12, 1);
  CopyTilesWithDefault(self + 0x28bd8, 0x16, 0x20);
  if (hit != 0) {
    B(0x25a1) = 1;
    SetTransferPromptEnabled(self, 1, 0);
    RefreshTransferPanelEntrySprites(self, (u8 *)&((Sprite *)(self + 0x94ac))[3], target_022055f8);
  }
}
