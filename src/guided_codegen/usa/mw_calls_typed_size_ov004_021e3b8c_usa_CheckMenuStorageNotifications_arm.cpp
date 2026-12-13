/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckCompanyNotice ov004_021e3b8c_usa_CheckMenuStorageNotifications
#define CountMenuStorageEntries target_0202a29c
#define GetLessonProgress target_0202a4b4
#define HasStorageNotification target_0202a328
#define UnlockNextEntryRow target_02029f7c
#define UnlockNextAlternateRow target_0202a0d0
#define AreAllSecondaryEntriesComplete target_0202a260
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define CountCompletedJobGroups target_021e3e34
#define ReadJobStates target_021e375c
#define AreAllPrimaryEntriesComplete target_0202a224
#define GetMenuSlotNotificationState target_021e37e4
#define HideControlAndRefresh target_02045e50
#define StartMaskTransition target_020463c0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
struct Receiver {
  u8 base[56];
};
/* The scene seen as its control base (at 0x38), the receiver of the
 * speech window's callbacks. */
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
extern "C" {
extern u8 gSaveManager[];
extern SceneCallback gNoCallback;
extern short gCompanyJob, gCompanyJobTop;
int GetLessonProgress(u8 *, int, int);
int CountMenuStorageEntries(u8 *, int), HasStorageNotification(u8 *), UnlockNextEntryRow(u8 *),
    CountCompletedJobGroups(CompanyScene *), UnlockNextAlternateRow(u8 *), AreAllSecondaryEntriesComplete(u8 *);
void ReadJobStates(CompanyScene *), AreAllPrimaryEntriesComplete(u8 *), GetMenuSlotNotificationState(CompanyScene *),
    HideControlAndRefresh(MenuMask *), StartMaskTransition(MenuMask *, int, int, int);
}
/* SaveRecord.flags (0x2B2C) and the bits read here. */
#define SAVE_FLAGS(save) (*(int *)((save) + 0x2b2c))
#define SAVE_FLAG_COMPANY_NAMED 0x10000  /* SAVE_FLAG_10000 in wwdiy/save.h; clear: notice 1 */
#define SAVE_FLAG_JOBS_DONE 0x200        /* probably: all jobs complete was handled */
#define SAVE_FLAG_TECHNIQUES_DONE 0x400  /* probably: all techniques complete was handled */
/* Lesson progress that opens the next kind: 7 game steps open records,
 * 2 record steps open comics (as CountMenuStorageEntries tests). */
#define RECORDS_OPEN_AT 7
#define COMICS_OPEN_AT 2

/* The notices (CompanyScene.notice), shown in the speech window. */
enum CompanyNotice {
    NOTICE_NONE = 0,
    NOTICE_NAME_COMPANY = 1,       /* the company has no name yet (flag 0x10000 clear) */
    NOTICE_RECORDS_OPEN = 2,       /* the record lesson becomes available */
    NOTICE_COMICS_OPEN = 3,        /* the comic lesson becomes available */
    /* 4, 6, 7: a kind's lessons are far enough and its maker is not open
     * yet (CountMenuStorageEntries); probably the messages 0x16E, 0x171
     * and 0x170 that open the Super MakerMatic 21, the Record and the
     * Comic MakerMatic. */
    NOTICE_GAMES_MAKER = 4,
    NOTICE_CLASS_START = 5,        /* startState was 2 */
    NOTICE_RECORDS_MAKER = 6,
    NOTICE_COMICS_MAKER = 7,
    NOTICE_STORAGE = 8,            /* HasStorageNotification */
    NOTICE_NEW_JOBS = 9,           /* UnlockNextEntryRow */
    NOTICE_NEW_TECHNIQUES = 10,    /* UnlockNextAlternateRow */
    NOTICE_TECHNIQUES_DONE = 11    /* AreAllSecondaryEntriesComplete */
};
#define SPEECH_OPEN 1
#define SPEECH_FRAMES 16

/* Picks the notice for `room` from the save and the scene, and opens the
 * speech window for it (locking the scene's input) when there is one.
 * The lobby checks only when showNotice is set; new jobs also select the
 * first job of the new group and re-read the job states. */
extern "C" void CheckCompanyNotice(CompanyScene *s,
                                                                 int room) {
  u8 *save = gSaveManager;
  switch (room) {
  case COMPANY_ROOM_LOBBY:
    if (s->showNotice) {
      if (!(SAVE_FLAGS(save) & SAVE_FLAG_COMPANY_NAMED))
        s->notice = NOTICE_NAME_COMPANY;
      else if (!GetLessonProgress(save, COMPANY_LESSON_RECORDS, 0) &&
               (unsigned)GetLessonProgress(save, COMPANY_LESSON_GAMES, 0) >= RECORDS_OPEN_AT)
        s->notice = NOTICE_RECORDS_OPEN;
      else if (!GetLessonProgress(save, COMPANY_LESSON_COMICS, 0) &&
               (unsigned)GetLessonProgress(save, COMPANY_LESSON_RECORDS, 0) >= COMICS_OPEN_AT)
        s->notice = NOTICE_COMICS_OPEN;
    }
    break;
  case COMPANY_ROOM_CLASS:
    if (CountMenuStorageEntries(save, COMPANY_LESSON_GAMES))
      s->notice = NOTICE_GAMES_MAKER;
    else if (CountMenuStorageEntries(save, COMPANY_LESSON_RECORDS))
      s->notice = NOTICE_RECORDS_MAKER;
    else if (CountMenuStorageEntries(save, COMPANY_LESSON_COMICS))
      s->notice = NOTICE_COMICS_MAKER;
    else if (HasStorageNotification(save))
      s->notice = NOTICE_STORAGE;
    if (s->startState == 2)
      s->notice = NOTICE_CLASS_START;
    s->startState = 0;
    break;
  case COMPANY_ROOM_JOBS:
    if (UnlockNextEntryRow(save)) {
      short index = CountCompletedJobGroups(s) * 4;
      gCompanyJob = index;
      gCompanyJobTop = index;
      s->notice = NOTICE_NEW_JOBS;
      ReadJobStates(s);
    } else if (!(SAVE_FLAGS(save) & SAVE_FLAG_JOBS_DONE))
      AreAllPrimaryEntriesComplete(save);
    break;
  case COMPANY_ROOM_DOJO:
    if (UnlockNextAlternateRow(save)) {
      s->notice = NOTICE_NEW_TECHNIQUES;
      GetMenuSlotNotificationState(s);
    } else if (!(SAVE_FLAGS(save) & SAVE_FLAG_TECHNIQUES_DONE) && AreAllSecondaryEntriesComplete(save))
      s->notice = NOTICE_TECHNIQUES_DONE;
    break;
  }
  if (!s->notice)
    return;
  HideControlAndRefresh(&s->speechWindow);
  s->speechWindow.receiver = (Parent *)(Scene *)s;
  s->speechWindow.done = gNoCallback;
  s->speechWindow.bits &= ~MASK_ENABLED;
  StartMaskTransition(&s->speechWindow, SPEECH_OPEN, SPEECH_FRAMES, -1);
  s->base.control.flags |= SCENE_CONTROL_LOCKED;
}
