/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadTransferPageResults ov005_021ec540_usa_ReadTransferPageResults
#define strcmp target_020ab570
#define IsValidArchiveHeader target_0202da58
#define IsCreationHeaderChecksumValid target_0202d95c
#define MemCopyAsm target_020956d8
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), RequestTransferChannelItem(u8 *, u8),
    QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
struct Field {
  u8 *name;
  int type;
  union {
    int number;
    u8 *data;
  };
  int size;
};
extern "C" {
extern u8 *target_021a2b90;
extern u8 target_02203b20[], target_02203b28[], target_02203b38[],
    target_02203b44[], target_02203b68[], target_02203b50[], target_02203b8c[],
    target_02203be0[], target_02203b9c[];
int strcmp(u8 *, u8 *), IsValidArchiveHeader(u8 *),
    IsCreationHeaderChecksumValid(u8 *, u8 *);
void MemCopyAsm(u8 *, u8 *, int);
}
extern "C" u8 target_02203b30[];

extern "C" void
ReadTransferPageResults(int count, Field **rows, u8 *s) {
  for (int i = 0; i < count; i++) {
    Field *row = rows[i];
    int seen = 0, id = -1, a = -1, b = -1, slot = -1;
    for (int j = 0; j < 10; j++) {
      u8 *name = row[j].name;
      if (!strcmp(name, target_02203b30)) {
        id = row[j].number;
        seen = 1;
      } else if (!strcmp(name, target_02203b20))
        a = row[j].number;
      else if (!strcmp(name, target_02203b28))
        b = row[j].number;
    }
    if (!seen)
      continue;
    if (a < 0 || b < 0 || a >= 3 || b >= 2)
      continue;
    for (unsigned k = 0; k < *(unsigned *)(target_021a2b90 + 0x10f4); k++) {
      if (id == *(int *)((target_021a2b90 + k * 4) + 0xf64)) {
        slot = *(int *)((target_021a2b90 + k * 4) + 0x102c);
        break;
      }
    }
    if (slot < 0)
      continue;
    u8 *target = target_021a2b90 + 0x10f8 + slot * 168 + a * 56 + b * 28;
    target[0] = 1;
    for (int j = 0; j < 10; j++) {
      u8 *name = row[j].name;
      if (!strcmp(name, target_02203b38))
        *(int *)(target + 4) = row[j].number;
      else if (!strcmp(name, target_02203b44))
        *(int *)(target + 8) = row[j].number;
      else if (!strcmp(name, target_02203b68))
        *(int *)(target + 16) = row[j].number;
      else if (!strcmp(name, target_02203b50))
        MemCopyAsm(
            row[j].data,
            target_021a2b90 + 0x31c8 + slot * 1536 + a * 512 + b * 256, 256);
      else if (!strcmp(name, target_02203b8c))
        *(int *)(target + 20) = row[j].number;
      else if (!strcmp(name, target_02203be0))
        *(int *)(target + 12) = row[j].number;
      else if (!strcmp(name, target_02203b9c))
        *(int *)(target + 24) = row[j].number;
    }
    u8 *data = target_021a2b90 + 0x31c8 + slot * 1536 + a * 512 + b * 256;
    if (!IsValidArchiveHeader(data) || !IsCreationHeaderChecksumValid(data, s + 0x4ba80))
      *(int *)(target + 8) = 0;
  }
}
