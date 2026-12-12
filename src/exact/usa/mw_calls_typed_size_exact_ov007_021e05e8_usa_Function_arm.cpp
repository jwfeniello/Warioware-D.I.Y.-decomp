/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRecordPlayerTouch ov007_021e05e8_usa_Function
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define InitTempoTiming target_020346e8
#define UpdateSceneControls_021e3714 target_021e3714
#define HideBgLayers_021e2bb4 target_021e2bb4
#define BuildRecordBankPlaylist target_021e39ac
#define BuildRecordPlayOrder target_021e3be4
#define OpenSelectedRecordSlot target_021e2be8
#define DrawRecordCardLabels target_021e30b0
#define ComputePlaybackTempoStep target_021e40bc
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
#pragma always_inline on

struct Pair {
  s32 v[2];
};

struct Slot {
  u8 pad[0xc2];
  u8 mark;
  u8 pad2[0x154 - 0xc3];
  u8 sprite[0x170 - 0x154];
};

struct Entry {
  s32 a;
  s32 b;
  s32 c;
};

struct Info {
  u8 pad[0x100];
  u8 a;
  u8 b;
};

struct Obj {
  u8 pad[0x14];
  s16 x;
  s16 y;
  u8 pad18[0x5c - 0x18];
  Pair p5c;
  u8 pad64[0x74 - 0x64];
  Pair p74;
  u8 pad7c[0xbc - 0x7c];
  u8 idx;
};

struct Scene {
  u8 pad0[0x4000];
  Slot slots[0xb];
  u8 pad4fb4[0xf350 - 0x4000 - 0xb * 0x170];
  u8 snd[8];
  u8 snd2[8];
  Entry entries[11];
  u8 padf3e0[0x11380 - 0xf360 - 11 * 12];
  s32 cur;
  u8 pad11384[0x11928 - 0x11384];
  s32 f928;
  s32 scroll;
  s32 f930;
  s32 f934;
  s32 f938;
  s32 f93c;
  s32 top;
  s32 order[6];
  u8 pad1195c[0x11c40 - 0x1195c];
  s32 sel;
  s32 ids[(0x11f14 - 0x11c44) / 4];
  u8 f14[4];
  s32 f18;
  s32 f1c;
  u8 pad20[0x11f3c - 0x11f20];
  u8 f3c;
  u8 pad3d[0x11f54 - 0x11f3d];
  s32 f54;
  s32 f58;
  u8 pad5c[0x11f74 - 0x11f5c];
  s32 f74;
  s32 f78;
  u8 pad7c[0x11fb0 - 0x11f7c];
  Info *info;
};

struct Layout {
  u8 pad[0x18];
  Pair p18;
  u8 pad20[0x108 - 0x20];
  Pair p108;
};

extern "C" void PlaySoundEffect(void *, int);
extern "C" void SetEntryAnimation(void *, int, int);
extern "C" int GetAbsoluteX(Obj *);
extern "C" int GetAbsoluteY(Obj *);
extern "C" void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
extern "C" void InitTempoTiming(void *, int);
extern "C" void UpdateSceneControls_021e3714(Scene *);
extern "C" void HideBgLayers_021e2bb4(Scene *);
extern "C" void BuildRecordBankPlaylist(Scene *, int);
extern "C" void BuildRecordPlayOrder(Scene *, int);
extern "C" int OpenSelectedRecordSlot(Scene *, int);
extern "C" void DrawRecordCardLabels(Scene *);
extern "C" void ComputePlaybackTempoStep(Scene *);
extern "C" void SetControlPositionAndRefresh(void *, int, s16);
extern "C" u16 *GetTouchPosition(void *);
extern "C" Layout target_021e5260;
extern "C" u8 gTouchInput[];

extern "C" void HandleRecordPlayerTouch(Scene *self, Obj *obj) {
  int idx = obj->idx;
  if (idx != 0 && self->entries[idx - 1].a == -1)
    return;
  int same = 0;
  if (self->cur == idx)
    same = 1;
  if (!same || idx != 0)
    PlaySoundEffect(self->snd, 0xe);
  self->cur = idx;
  if (idx == 0)
    SetEntryAnimation(self->slots[10].sprite, 0, 0);
  else
    SetEntryAnimation(self->slots[10].sprite, 0, 1);
  int a = GetAbsoluteX(obj);
  int b = GetAbsoluteY(obj);
  MoveWidgetToAbsolutePositionAlt(self->slots[10].sprite, a, b, 8, 4);
  InitTempoTiming(self->f14, 0);
  UpdateSceneControls_021e3714(self);
  HideBgLayers_021e2bb4(self);
  self->sel = 0;
  self->f928 = 0;
  self->scroll = 0;
  self->f930 = 0;
  self->f93c = 0;
  self->f934 = self->scroll;
  self->top = 0;
  for (int i = 0; i < 6; i++)
    self->order[i] = i;
  if (!same) {
    BuildRecordBankPlaylist(self, self->cur);
    BuildRecordPlayOrder(self, self->f3c);
  }
  if (OpenSelectedRecordSlot(self, self->ids[self->sel])) {
    DrawRecordCardLabels(self);
    self->f18 = self->info->a;
    int v = self->info->b;
    if (v == -1)
      v = 0x78;
    else
      v = v * 10 + 0x3c;
    self->f1c = v;
    ComputePlaybackTempoStep(self);
  }
  for (int i = 0; i < 10; i++) {
    int s = self->entries[i].c;
    if (s >= 0)
      *((u8 *)self + (i + 1) * 0x170 + 0x40c2) = s + 1;
  }
  int scroll = self->scroll;
  int base = self->ids[self->sel];
  SetControlPositionAndRefresh((u8 *)self + 0x872c, 0x7c,
                  (s16)((base - scroll / 16) * 16 + 0x5a - scroll % 16));
  if (idx != 0) {
    Pair p1;
    Pair p2;
    p1 = target_021e5260.p108;
    p1.v[1] -= 0x70;
    obj->p74 = p1;
    p2 = target_021e5260.p18;
    p2.v[1] -= 0x70;
    obj->p5c = p2;
    self->f54 = GetTouchPosition(gTouchInput)[0];
    self->f58 = GetTouchPosition(gTouchInput)[1];
    self->f74 = obj->x;
    self->f78 = obj->y;
    self->slots[idx].mark = 0;
    PlaySoundEffect(self->snd2, 0xee);
  }
}
