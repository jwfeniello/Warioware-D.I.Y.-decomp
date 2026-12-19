/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerEditButton ov012_021e1d58_usa_Function
#define gNoCallback target_020bfc00
#define gMakerArtItem target_021a2ca8
#define gMakerAssemblyItem target_021a2ca4
#define gMakerInfoItem target_021a2bd4
#define PlaySoundEffect target_02005ba4
#define ShowPromptSingleA target_02038514
#define GetMessageString target_0200c3cc
#define IsMakerCommandLocked target_021e9f64
#define IsMakerTitleLocked target_021e9fb8
#define IsMakerLengthLocked target_021e9ffc
#define PlayMotionWithCallback target_0200ee5c
#define gSaveWriteRecord target_021cb850
#define gMessageBank target_021a2760
#define IsObjectSlotUsed target_02030964
#define GetFreeObjectTileCount target_0203135c
#define CountUsedObjectSlots target_0203137c
#define SetLargePromptLayoutMessage target_02038ab8
#define SizePromptToText target_020388fc
#define IsMakerBackgroundLocked target_021e9e10
#define IsMakerObjectLocked target_021e9e64
#define IsMakerSongLocked target_021e9ebc
#define IsMakerRulesLocked target_021e9f10
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartMotionDelay target_0200f274
#define DrawPromptTextLayer target_02038ca0
#define StartDisplayFade target_02012198
#define StopMusic target_02005f8c
#define gSaveManagerHigh target_021cad24
#define gMakerCallbacks target_021ecd00
#define gSound target_020ca010
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Pair {
  u32 a;
  u32 b;
};

extern "C" {
int IsObjectSlotUsed(void *, int);
int GetFreeObjectTileCount(void *);
int CountUsedObjectSlots(void *);
void PlaySoundEffect(void *, int);
void SetLargePromptLayoutMessage(void *, int, void *, int);
void ShowPromptSingleA(void *, u32, u32, s32, s32);
int GetMessageString(void *, int);
void SizePromptToText(void *, void *, int, int, int, int, int, int);
int IsMakerCommandLocked(void *);
int IsMakerTitleLocked(void *);
int IsMakerLengthLocked(void *);
int IsMakerBackgroundLocked(void *);
int IsMakerObjectLocked(void *, int);
int IsMakerSongLocked(void *);
int IsMakerRulesLocked(void *);
void ShowButtonStateAndPlaySound(void *, int, int, int, int);
void StartMotionDelay(void *, int);
void DrawPromptTextLayer(void *, void *, int);
void StartDisplayFade(void *, int, int, int, int);
void StopMusic(void *, int);
void PlayMotionWithCallback(void *, int, u32, u32);

extern s32 gMakerArtItem;
extern s32 gMakerAssemblyItem;
extern s32 gMakerInfoItem;
extern u8 *gSaveWriteRecord;
extern u8 gSaveManagerHigh[];
extern u8 gMakerCallbacks[];
extern u8 gMessageBank[];
extern u8 gSound[];
extern Pair gNoCallback;
}

#define W(o) (*(s32 *)(self + (o)))
#define E(o) (*(s32 *)(gMakerCallbacks + (o)))
#define STATE (*(s16 *)(self + 0x296a))
#define SHOW(r) ShowButtonStateAndPlaySound(self, arg, 0, (r) != 0 ? 3 : 1, 0)
#define OPEN(r, o)                                                             \
  do {                                                                         \
    SHOW(r);                                                                   \
    self[0x58] |= 0x80;                                                        \
    StartMotionDelay(self + 0x38, 8);                                           \
    W(0xec) = E(o);                                                            \
    W(0xf0) = E((o) + 4) - 0x70;                                               \
  } while (0)

/* The Edit button of the chosen item. Refuses a new object without free
 * capacity ("You don't have enough points to make a new object!") and the AI
 * of a game without objects ("You need at least one object before you can
 * set AI!"). The command text, the title and the length are edited on this
 * screen; anything else fades out to its editor. */
extern "C" void PressMakerEditButton(u8 *self, int arg) {
  switch (STATE) {
  case 0: {
    int n = gMakerArtItem - 1;
    if (n >= 0 && IsObjectSlotUsed(gSaveWriteRecord, n) == 0 &&
        GetFreeObjectTileCount(gSaveWriteRecord) == 0) {
      PlaySoundEffect(self + 0x285c, 3);
      SetLargePromptLayoutMessage(self, 0xa000a, self + 0x27f8, 0x260);
      ShowPromptSingleA(self, gNoCallback.a, gNoCallback.b, E(0x388), E(0x38c) - 0x70);
      return;
    }
    break;
  }
  case 2:
    if (gMakerAssemblyItem == 0) {
      if (CountUsedObjectSlots(*(u8 **)(gSaveManagerHigh + 0xb2c)) == 0) {
        PlaySoundEffect(self + 0x285c, 3);
        int s = GetMessageString(gMessageBank, 0xa0009);
        SizePromptToText(self, self + 0x27f8, s, 0x260, 1, 0xb, 0xc, 0x14);
        ShowPromptSingleA(self, gNoCallback.a, gNoCallback.b, gNoCallback.a,
                        gNoCallback.b);
        return;
      }
    } else if (gMakerAssemblyItem == 1) {
      OPEN(IsMakerCommandLocked(self), 0x120);
      return;
    }
    break;
  case 3:
    if (gMakerInfoItem == 0) {
      OPEN(IsMakerTitleLocked(self), 0x1c0);
      return;
    } else if (gMakerInfoItem == 1) {
      OPEN(IsMakerLengthLocked(self), 0x2a0);
      DrawPromptTextLayer(self, self + 0x2578, GetMessageString(gMessageBank, 0xa001d));
      return;
    }
    break;
  }

  switch (STATE) {
  case 0:
    if (gMakerArtItem == 0) {
      SHOW(IsMakerBackgroundLocked(self));
    } else {
      SHOW(IsMakerObjectLocked(self, gMakerArtItem - 1));
    }
    break;
  case 1:
    SHOW(IsMakerSongLocked(self));
    break;
  case 2:
    if (gMakerAssemblyItem == 0) {
      SHOW(IsMakerRulesLocked(self));
    } else {
      SHOW(IsMakerCommandLocked(self));
    }
    break;
  case 3:
    if (gMakerInfoItem == 0) {
      SHOW(IsMakerTitleLocked(self));
    } else {
      SHOW(IsMakerLengthLocked(self));
    }
    break;
  }
  StartDisplayFade(self + 0x1e414, 2, 0x10, 1, 1);
  W(0x1e4c8) = E(0x390);
  W(0x1e4cc) = E(0x394) - 0x70;
  StopMusic(gSound, 0x10);
  if (STATE == 0 && gMakerArtItem != 0) {
    PlayMotionWithCallback(self + 0xcca4, 0, gNoCallback.a, gNoCallback.b);
    PlayMotionWithCallback(self + 0xd05c, 0, gNoCallback.a, gNoCallback.b);
  }
}
