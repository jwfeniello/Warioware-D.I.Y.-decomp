/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCreationRecordPreview ov012_021e534c_usa_OpenCreationRecordPreview
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
typedef unsigned char u8;
struct SaveStore {
  u8 pad[0x3000];
  u8 original[0x10000], preview[0x15000];
  u8 gap[0xb2c];
  u8 *active;
};
extern "C" SaveStore gSaveManager;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021ecd00[];
extern Callback gNoCallback;
extern u8 target_021a2b66, target_020ca010[];
extern int target_021a2ca8, target_021a2c98;
void target_0202f1a8(u8 *, u8 *, int, int, u8 *),
    SetAnimationCallback(u8 *, int, Callback), RestartControlAnimation(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}

extern "C" void OpenCreationRecordPreview(u8 *s) {
  u8 *preview = gSaveManager.preview;
  target_0202f1a8(preview, gSaveManager.original, s[0x5ec8], target_021a2ca8 - 1,
                  s + 0x1e828);
  gSaveManager.active = preview;
  target_021a2b66 = 0;
  target_021a2c98 = *(volatile int *)(&target_021a2ca8) - 1;
  SetAnimationCallback(s + 0xcca4, 0, gNoCallback);
  SetAnimationCallback(s + 0xd05c, 0, gNoCallback);
  RestartControlAnimation(s + 56, 32);
  *(Callback *)(s + 0xec) = static_cast<Callback>(target_021ecd00[90]);
  ShowControlWithParams(s + 0x1e414, 2, 16, 1, 1);
  ResetMenuSoundState(target_020ca010, 16);
}