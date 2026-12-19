/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginStoreDownload ov005_021ea880_usa_ClearTransferMenuRecords
#define MI_CpuFill8 target_0209561c
#define IsInStore target_021ea9f4
#define gCenterStepRequestContestEntries target_02205b90
#define ResetCenterStore target_021dee44
#define SetWeeklyGameCount target_021f0938
#define SetBigNameGameCount target_021f0a5c
#define ClearThemeShelves target_021f0c44
#define StartWifiStep target_021fc350
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepRequestContestEntries;
#define kRequestContestEntries gCenterStepRequestContestEntries  /* 021eaa24 */
#define kOpenStoreAfterDownload gCenterSteps[381]  /* 021eb4f4 */
extern "C" {
extern unsigned char *gCenterWork;
int IsInStore(CenterScene *);
void ResetCenterStore(unsigned char *store), SetWeeklyGameCount(CenterScene *, int),
    SetBigNameGameCount(CenterScene *, int), ClearThemeShelves(CenterScene *),
    MI_CpuFill8(unsigned char *, int, int);
}
/* CenterWork as bytes; the fields are those of CenterStore at 0xF64. */
#define WORK(offset) (gCenterWork + (offset))

/* Starts the download of everything the NinSoft Store shows: clears the
 * store's data, opens "Downloading information from the NinSoft Store...
 * Please wait." and begins with the player's entries in the design
 * challenge. The steps follow in this order: RequestContestEntries,
 * StopStorageService, RequestClosedFlag, ReadClosedFlag, ReadWeeklyEnd,
 * RequestContestFile, RequestContestText, ReadContestText,
 * RequestListFiles, SortListFiles, RequestThemeFiles, RequestThemeText,
 * ReadThemeText. Once there is no step left, OpenStoreAfterDownload. */
extern "C" void BeginStoreDownload(CenterScene *scene) {
  ResetCenterStore(WORK(0xf64));
  WORK(0x1041)[0] = 0;                     /* store.closed */
  WORK(0x1042)[0] = 0;                     /* store.weeklyEnded */
  SetWeeklyGameCount(scene, 0);
  SetBigNameGameCount(scene, 0);
  ClearThemeShelves(scene);
  *(int *)WORK(0x1bc4) = 0;                /* store.contestCount */
  MI_CpuFill8(WORK(0x1d58), 0, 28);        /* store.contestEntry */
  MI_CpuFill8(WORK(0x1d74), 0, 28);        /* store.markExists ... */
  MI_CpuFill8(WORK(0x1c78), 0, CENTER_THEME_TEXT); /* store.contestText */
  StartWifiStep(scene, kRequestContestEntries);
  MenuSprite *box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x83)), box, &scene->baseWindow1);
  SceneCallback onClose = kOpenStoreAfterDownload;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  SceneCallback *const next = &onClose;
  box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
  ShowPromptPlain(scene, box, *next);
  PlaySoundEffect(scene->soundA, CENTER_SOUND_WAITING);
}
