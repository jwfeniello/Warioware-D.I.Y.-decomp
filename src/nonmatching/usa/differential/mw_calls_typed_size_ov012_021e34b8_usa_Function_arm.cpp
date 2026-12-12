/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEffect target_02005ba4
#define GetFreeObjectTileCount target_0203135c
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define GetObjectTotalCapacity target_02031188
#define SetCreationPreviewSprite target_021e88a0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetCreationCapacitySprite target_021e87d4
#define DuplicateMicrogameObject target_0202f00c
#define CopyMicrogameObjectRules target_0202ff04
#define MoveSpriteToObjectPos target_0200f144
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define RefreshObjectSlotButtons target_021e8460
#define CreateMicrogamePreviewRuntime target_021e7014
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Pair {
  u32 a;
  u32 b;
};

extern "C" {
int GetObjectTotalCapacity(void *, int);
void PlaySoundEffect(void *, int);
int GetFreeObjectTileCount(void *);
void SetCreationPreviewSprite(void *, int);
void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
void SetCreationCapacitySprite(void *, int);
void DuplicateMicrogameObject(void *, int, int);
void CopyMicrogameObjectRules(void *, int, int);
void MoveSpriteToObjectPos(void *, void *, int, int);
void target_021e896c(void *, int, int);
void SetAnimationActive(void *, int);
void target_021e7318(void *);
void RefreshCreationModeStatusDisplay(void *);
void RefreshObjectSlotButtons(void *);
void SetControlVisibility(void *, int);
void CreateMicrogamePreviewRuntime(void *);

extern u8 *target_021cb850;
extern s32 target_021a2ca8;
extern u8 target_021ecd00[];
extern Pair target_020bfc00;
}

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define E(o) W(target_021ecd00, o)
#define SLOT W(self, 0x1e800)

extern "C" void ov012_021e34b8_usa_Function(u8 *self, u8 *obj) {
  s32 t = W(obj, 0xc);
  s32 k = t >> 12;
  s32 m = GetObjectTotalCapacity(target_021cb850, SLOT - 1);
  if (m >= (t >> 12) && (k & 1)) {
    PlaySoundEffect(self + 0x285c, 0x27);
  }
  if (k > m) {
    k = m;
  }
  SetCreationPreviewSprite(self, GetFreeObjectTileCount(target_021cb850) - k);
  if (W(obj, 0xc) < ((m + 0x1e) << 12)) {
    return;
  }
  self[0xcb0] &= ~1;
  MoveWidgetToAbsolutePositionAlt(self + 0x997c, 0, 0, 8, 4);
  W(self, 0x9a30) = E(0x1f0);
  W(self, 0x9a34) = E(0x1f4) - 0x70;
  SetCreationCapacitySprite(self, GetFreeObjectTileCount(target_021cb850) - k);
  DuplicateMicrogameObject(target_021cb850, SLOT - 1, target_021a2ca8 - 1);
  if (self[0x1e818] != 0) {
    CopyMicrogameObjectRules(target_021cb850, SLOT - 1, target_021a2ca8 - 1);
  }
  u8 *base = self + 0x9a54;
  for (int i = 1; i <= 0xf; i++) {
    u8 *s = base + i * 0x170;
    *(u16 *)(s + 0x164) &= ~0xf000;
    s[0x20] &= ~0x80;
  }
  SLOT = -1;
  W(obj, 0x5c) = target_020bfc00.a;
  W(obj, 0x60) = target_020bfc00.b;
  MoveSpriteToObjectPos(self + 0xb154, base + target_021a2ca8 * 0x170, 8, 4);
  target_021e896c(self, target_021a2ca8 - 1, 0);
  SetAnimationActive(self + 0xcca4, 0);
  SetAnimationActive(self + 0xd05c, 0);
  target_021e7318(self);
  RefreshCreationModeStatusDisplay(self);
  RefreshObjectSlotButtons(self);
  self[0x28b4] &= ~0x80;
  SetControlVisibility(self + 0x3d54, 1);
  SetControlVisibility(self + 0x43ec, 0);
  CreateMicrogamePreviewRuntime(self);
  PlaySoundEffect(self + 0x285c, 0x23);
}
