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
extern u8 target_021a2760[], target_021a2d24[];
extern MemberCallbackRecord target_020c28d0[], target_020bfc00;
const char *target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, const char *, int, int, int, int, int),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord);
int target_0202a4b4(u8 *, int, int);
void target_0202a4a0(u8 *, int, int, int), target_0200aa2c(u8 *, int),
    target_0203a2dc(u8 *, int), target_02005ba4(u8 *, int);
}

extern "C" void main_0204e84c_usa_ShowSceneProgressPrompt(u8 *scene) {
  EntryList list = target_020b86b4;
  const char *text = target_0200c3cc(target_021a2760, 3);
  target_020388fc(scene, scene + 0x24d8, text, 0x300, 1, 11, 12, 20);
  MemberCallbackRecord close = target_020c28d0[10];
  close.encodedThisAdjustment -= 112;
  target_020386ec(scene, scene + 0xb584, close);
  ScriptProgress *progress = &target_021cc990;
  int level = progress->level;
  if (level + 2 >
      target_0202a4b4(target_021a2d24, progress->group, progress->item))
    target_0202a4a0(target_021a2d24, progress->group, progress->item,
                    (u8)(progress->level + 2));
  target_0200aa2c(scene + 0xb64c, 41);
  MemberCallbackRecord next = target_020c28d0[5];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0xb638) = next;
  target_0203a2dc(scene + 0xb584, list.entries[progress->group]);
  target_02005ba4(scene + 0x120, 88);
  *(MemberCallbackRecord *)(scene + 0x94) = target_020bfc00;
}
