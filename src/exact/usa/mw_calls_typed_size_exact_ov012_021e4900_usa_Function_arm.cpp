/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleObjectAnimationMenuAction ov012_021e4900_usa_Function
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetFreeObjectTileCount target_0203135c
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationCapacity target_02031200
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define CountObjectAnimations target_02031408
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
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

struct Receiver { u8 base[56]; };
struct Parent { int entry; };
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
int GetFreeObjectTileCount(void *);
int GetObjectAnimationByte16(void *, int, int);
int GetObjectAnimationCapacity(void *, int, int);
void SetEntryAnimation(void *, int, int);
void EnableButtonAndRefresh(void *);
void CloseControlIfOpen(void *);
int CountObjectAnimations(void *, int);
void ActivateButtonAndPlaySound(void *, int, int, int, int);
void SetAnimationActive(void *, int);
void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
void RestartControlAnimation(void *, int);
void PlaySoundEffect(void *, int);
void ShowSelectionPromptMessage(void *, int, void *, int);
void ConfigurePromptWindow_02038514(void *, Callback, Callback);

extern u8 *target_021cb850;
extern s32 target_021a2c98;
extern u8 target_021b5d24[];
extern u8 target_021ecd00[];
extern Callback target_020bfc00;
}

#define W(o) (*(s32 *)(self + (o)))
#define E(o) (*(s32 *)(target_021ecd00 + (o)))
#define MARK(i) self[0x1e828 + (i)]
#define BAR (self + 0x8ce4)
#define OPEN(o)                 \
  do {                          \
    RestartControlAnimation(self + 0x38, 8); \
    *(Callback *)(self + 0xec) = static_cast<Callback>(((Action *)target_021ecd00)[(o) / 8]); \
    self[0x58] |= 0x80;         \
  } while (0)

extern "C" void HandleObjectAnimationMenuAction(u8 *self, int arg) {
  int any;
  int d;
  int i;
  int rem;
  int j;
  u8 **gp;
  any = 0;
  for (i = 0; i < 4; i++) {
    MARK(i) = 0;
  }
  rem = GetFreeObjectTileCount(target_021b5d24);
  gp = &target_021cb850;
  for (j = 0; j < 4; j++) {
    if (GetObjectAnimationByte16(*gp, target_021a2c98, j) != 0) {
      d = rem - GetObjectAnimationCapacity(*gp, target_021a2c98, j);
      if (d >= 0) {
        rem = d;
        any = 1;
        MARK(j) = 1;
        SetEntryAnimation(BAR, 0, 0);
      }
    }
  }
  if (any) {
    EnableButtonAndRefresh(BAR);
    SetEntryAnimation(BAR, 0, 0);
  } else {
    CloseControlIfOpen(BAR);
    SetEntryAnimation(BAR, 0, 2);
  }
  if (CountObjectAnimations(*gp, target_021a2c98) >= 2) {
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    self[0xcb0] &= ~1;
    SetAnimationActive(self + 0xd05c, 0);
    MoveWidgetToAbsolutePositionAlt(self + 0xd6f4, 8, 0, 8, 4);
    OPEN(0x380);
  } else if (any) {
    ActivateButtonAndPlaySound(self, arg, 0, 1, 0);
    self[0xcb0] &= ~1;
    MoveWidgetToAbsolutePositionAlt(self + 0xd6f4, 0x48, 0, 8, 4);
    SetAnimationActive(self + 0x625c, 0);
    OPEN(0x98);
  } else {
    for (int i = 0; i < 4; i++) {
      MARK(i) = 1;
    }
    PlaySoundEffect(self + 0x285c, 3);
    ShowSelectionPromptMessage(self, 0xa0002, self + 0x27f8, 0x260);
    ConfigurePromptWindow_02038514(self, target_020bfc00, static_cast<Callback>(((Action *)target_021ecd00)[0x180 / 8]));
  }
}
