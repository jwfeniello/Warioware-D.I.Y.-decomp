/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepMakerObjectCopy ov012_021e34b8_usa_Function
#define gSaveWriteRecord target_021cb850
#define gMakerArtItem target_021a2ca8
#define PlaySoundEffect target_02005ba4
#define GetFreeObjectTileCount target_0203135c
#define SetMotionReverse target_0200ee2c
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define CountObjectArtBlocks target_02031188
#define ShowArtCapacityDigitsAlt target_021e88a0
#define MoveDisplayObjectTo target_0200f084
#define ShowArtCapacityDigits target_021e87d4
#define DuplicateMicrogameObject target_0202f00c
#define CopyMicrogameObjectRules target_0202ff04
#define MoveDisplayObjectToObject target_0200f144
#define LayoutMakerAnimationPreviews target_021e896c
#define DrawMakerObjectIcons target_021e7318
#define RefreshMakerPartButtons target_021e7c8c
#define RefreshMakerArtButtons target_021e8460
#define DrawGameStartPictures target_021e7014
#define gMakerCallbacks target_021ecd00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct Pair {
  u32 a;
  u32 b;
};

extern "C" {
int CountObjectArtBlocks(void *, int);
void PlaySoundEffect(void *, int);
int GetFreeObjectTileCount(void *);
void ShowArtCapacityDigitsAlt(void *, int);
void MoveDisplayObjectTo(void *, int, int, int, int);
void ShowArtCapacityDigits(void *, int);
void DuplicateMicrogameObject(void *, int, int);
void CopyMicrogameObjectRules(void *, int, int);
void MoveDisplayObjectToObject(void *, void *, int, int);
void LayoutMakerAnimationPreviews(void *, int, int);
void SetMotionReverse(void *, int);
void DrawMakerObjectIcons(void *);
void RefreshMakerPartButtons(void *);
void RefreshMakerArtButtons(void *);
void SetControlVisibility(void *, int);
void DrawGameStartPictures(void *);

extern u8 *gSaveWriteRecord;
extern s32 gMakerArtItem;
extern u8 gMakerCallbacks[];
extern Pair gNoCallback;
}

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define E(o) W(gMakerCallbacks, o)
#define SLOT W(self, 0x1e800)

/* Step of an object copy: counts the free capacity down by the blocks the
 * copied object needs, with a tick for every other one, and half a second
 * after the count copies the art and, if chosen, the AI to the target and
 * brings the normal buttons back. */
extern "C" void StepMakerObjectCopy(u8 *self, u8 *obj) {
  s32 t = W(obj, 0xc);
  s32 k = t >> 12;
  s32 m = CountObjectArtBlocks(gSaveWriteRecord, SLOT - 1);
  if (m >= (t >> 12) && (k & 1)) {
    PlaySoundEffect(self + 0x285c, 0x27);
  }
  if (k > m) {
    k = m;
  }
  ShowArtCapacityDigitsAlt(self, GetFreeObjectTileCount(gSaveWriteRecord) - k);
  if (W(obj, 0xc) < ((m + 0x1e) << 12)) {
    return;
  }
  self[0xcb0] &= ~1;
  MoveDisplayObjectTo(self + 0x997c, 0, 0, 8, 4);
  W(self, 0x9a30) = E(0x1f0);
  W(self, 0x9a34) = E(0x1f4) - 0x70;
  ShowArtCapacityDigits(self, GetFreeObjectTileCount(gSaveWriteRecord) - k);
  DuplicateMicrogameObject(gSaveWriteRecord, SLOT - 1, gMakerArtItem - 1);
  if (self[0x1e818] != 0) {
    CopyMicrogameObjectRules(gSaveWriteRecord, SLOT - 1, gMakerArtItem - 1);
  }
  u8 *base = self + 0x9a54;
  for (int i = 1; i <= 0xf; i++) {
    u8 *s = base + i * 0x170;
    *(u16 *)(s + 0x164) &= ~0xf000;
    s[0x20] &= ~0x80;
  }
  SLOT = -1;
  W(obj, 0x5c) = gNoCallback.a;
  W(obj, 0x60) = gNoCallback.b;
  MoveDisplayObjectToObject(self + 0xb154, base + gMakerArtItem * 0x170, 8, 4);
  LayoutMakerAnimationPreviews(self, gMakerArtItem - 1, 0);
  SetMotionReverse(self + 0xcca4, 0);
  SetMotionReverse(self + 0xd05c, 0);
  DrawMakerObjectIcons(self);
  RefreshMakerPartButtons(self);
  RefreshMakerArtButtons(self);
  self[0x28b4] &= ~0x80;
  SetControlVisibility(self + 0x3d54, 1);
  SetControlVisibility(self + 0x43ec, 0);
  DrawGameStartPictures(self);
  PlaySoundEffect(self + 0x285c, 0x23);
}
