/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationModePrompt ov012_021dfd4c_usa_Function
#define MemCopyAsm target_020956d8
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define IsValidArchiveHeader target_0202da58
#define SelectFirstAvailableCreationSlot_021e4774 target_021e4774
#define DrawSongOverviewNotes target_021e8c5c
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define PlaySoundEffect target_02005ba4
#define ShowControlWithParams target_02012198
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

union Pair {
  struct {
    u32 a;
    u32 b;
  };
  u32 w[2];
};

extern "C" {
int IsValidArchiveHeader(void *);
void target_021e00d8(void *);
void target_021e5844(void *);
void SelectFirstAvailableCreationSlot_021e4774(void *);
void MemCopyAsm(void *, void *, int);
void DrawSongOverviewNotes(void *);
void target_021e914c(void *);
void DrawCreationModeBackgrounds(void *);
void RefreshCreationModeStatusDisplay(void *);
int GetMessageString(void *, int);
void SizePromptToText(void *, void *, int, int, int, int, int, int);
void ConfigurePromptWindow_02038514(void *, Pair, Pair);
void PlaySoundEffect(void *, int);
void ShowControlWithParams(void *, int, int, int, int);

extern u8 target_021a2b66[];
extern u8 target_021a5d24[];
extern s32 target_021a2cb0;
extern s32 target_021a2ca8;
extern s32 target_021a2c98;
extern s32 target_021a2c9c;
struct Cad {
  u8 pad[0xb0c];
  s32 mode;
  u8 pad2[0x1c];
  u8 *cur;
};
extern Cad gSaveManagerHigh;
extern u8 target_021a8d24[];
extern u8 *target_021cb850;
extern u8 target_021b5d24[];
extern u8 target_021b1685[];
extern u8 target_021a5e2b[];
extern u8 gMessageBank[];
extern Pair gNoCallback;
}

#define CUR (gSaveManagerHigh.cur)

extern "C" void ShowCreationModePrompt(u8 *self) {
  if (target_021a2b66[0] != 0) {
    u8 *f = target_021a5d24;
    if (IsValidArchiveHeader(f) != 0) {
      switch (target_021a2cb0) {
      case 0:
        if (target_021a2ca8 == 0) {
          CUR = f;
          target_021a8d24[0x101] = 0;
          target_021e00d8(self);
          target_021e5844(self);
        } else {
          CUR = f;
          target_021e00d8(self);
          SelectFirstAvailableCreationSlot_021e4774(self);
        }
        break;
      case 1: {
        if (gSaveManagerHigh.mode == 0) {
          u8 **cb = &CUR;
          *cb = target_021b5d24;
          target_021a2b66[0] = 0;
          target_021a2c98 = target_021a2ca8 - 1;
          target_021e00d8(self);
          MemCopyAsm(target_021b1685, *cb + 0xb961, 0x114);
        } else {
          u8 **cb = &CUR;
          *cb = target_021b5d24;

          target_021a2b66[0] = 0;
          target_021a2c98 = target_021a2ca8 - 1;
          target_021e00d8(self);
          MemCopyAsm(target_021a5e2b + target_021a2c9c * 0x114, *cb + 0xb961, 0x114);
        }
        DrawSongOverviewNotes(self);
        target_021e914c(self);
        DrawCreationModeBackgrounds(self);
        RefreshCreationModeStatusDisplay(self);
        int str = GetMessageString(gMessageBank, 0xa0005);
        SizePromptToText(self, self + 0x27e4, str, 0x260, 1, 0xb, 0xc, 0x14);
        Pair t = gNoCallback;
        ConfigurePromptWindow_02038514(self, t, t);
        PlaySoundEffect(self + 0x285c, 0x23);
        break;
      }
      }
    } else {
      CUR = target_021b5d24;
      target_021a2b66[0] = 0;
      target_021a2c98 = target_021a2ca8 - 1;
      target_021e00d8(self);
    }
  } else {
    target_021e00d8(self);
  }
  ShowControlWithParams(self + 0x1e414, 1, 0x10, 1, 1);
  *(Pair *)(self + 0x1e4c8) = gNoCallback;
}
