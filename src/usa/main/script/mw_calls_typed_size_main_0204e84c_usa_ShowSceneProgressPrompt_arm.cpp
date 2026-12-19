/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveLessonProgress main_0204e84c_usa_ShowSceneProgressPrompt
#define gSaveManager target_021a2d24
#define gEventSceneCallbacks target_020c28d0
#define gLessonSaveJobs target_020b86b4
#define gTutorialScript target_021cc990
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptPlain target_020386ec
#define GetLessonProgress target_0202a4b4
#define SetLessonProgress target_0202a4a0
#define SetSpriteAnimationIndex target_0200aa2c
#define StartSaveJob target_0203a2dc
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
struct EntryList {
  int entries[3];
};
struct ScriptProgress {
  u8 pad[0xe0];
  int group, item, level;
};
extern "C" {
extern EntryList gLessonSaveJobs;
extern ScriptProgress gTutorialScript;
extern u8 gMessageBank[], gSaveManager[];
extern MemberCallbackRecord gEventSceneCallbacks[], gNoCallback;
const char *GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, const char *, int, int, int, int, int),
    ShowPromptPlain(u8 *, u8 *, MemberCallbackRecord);
int GetLessonProgress(u8 *, int, int);
void SetLessonProgress(u8 *, int, int, int), SetSpriteAnimationIndex(u8 *, int),
    StartSaveJob(u8 *, int), PlaySoundEffect(u8 *, int);
}

extern "C" void SaveLessonProgress(u8 *scene) {
  EntryList list = gLessonSaveJobs;
  const char *text = GetMessageString(gMessageBank, 3);
  SizePromptToText(scene, scene + 0x24d8, text, 0x300, 1, 11, 12, 20);
  MemberCallbackRecord close = gEventSceneCallbacks[10];
  close.encodedThisAdjustment -= 112;
  ShowPromptPlain(scene, scene + 0xb584, close);
  ScriptProgress *progress = &gTutorialScript;
  int level = progress->level;
  if (level + 2 >
      GetLessonProgress(gSaveManager, progress->group, progress->item))
    SetLessonProgress(gSaveManager, progress->group, progress->item,
                    (u8)(progress->level + 2));
  SetSpriteAnimationIndex(scene + 0xb64c, 41);
  MemberCallbackRecord next = gEventSceneCallbacks[5];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0xb638) = next;
  StartSaveJob(scene + 0xb584, list.entries[progress->group]);
  PlaySoundEffect(scene + 0x120, 88);
  *(MemberCallbackRecord *)(scene + 0x94) = gNoCallback;
}
