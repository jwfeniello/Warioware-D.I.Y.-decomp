/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneProgressPrompt main_0204e84c_usa_ShowSceneProgressPrompt
#define gSaveManager target_021a2d24
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_020386ec target_020386ec
#define GetSceneRecordProgress target_0202a4b4
#define SetSceneRecordProgress target_0202a4a0
#define SetSpriteAnimationIndex target_0200aa2c
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct EntryList {
  int entries[3];
};
struct ScriptProgress {
  u8 pad[0xe0];
  int group, item, level;
};
extern "C" {
extern EntryList target_020b86b4;
extern ScriptProgress target_021cc990;
extern u8 gMessageBank[], gSaveManager[];
extern MemberCallbackRecord target_020c28d0[], gNoCallback;
const char *GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, const char *, int, int, int, int, int),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord);
int GetSceneRecordProgress(u8 *, int, int);
void SetSceneRecordProgress(u8 *, int, int, int), SetSpriteAnimationIndex(u8 *, int),
    GetScenePromptConfig(u8 *, int), PlaySoundEffect(u8 *, int);
}

extern "C" void ShowSceneProgressPrompt(u8 *scene) {
  EntryList list = target_020b86b4;
  const char *text = GetMessageString(gMessageBank, 3);
  SizePromptToText(scene, scene + 0x24d8, text, 0x300, 1, 11, 12, 20);
  MemberCallbackRecord close = target_020c28d0[10];
  close.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020386ec(scene, scene + 0xb584, close);
  ScriptProgress *progress = &target_021cc990;
  int level = progress->level;
  if (level + 2 >
      GetSceneRecordProgress(gSaveManager, progress->group, progress->item))
    SetSceneRecordProgress(gSaveManager, progress->group, progress->item,
                    (u8)(progress->level + 2));
  SetSpriteAnimationIndex(scene + 0xb64c, 41);
  MemberCallbackRecord next = target_020c28d0[5];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0xb638) = next;
  GetScenePromptConfig(scene + 0xb584, list.entries[progress->group]);
  PlaySoundEffect(scene + 0x120, 88);
  *(MemberCallbackRecord *)(scene + 0x94) = gNoCallback;
}
