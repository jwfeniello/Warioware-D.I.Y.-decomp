/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadTaggedTransferRecords ov005_021eb00c_usa_ReadTaggedTransferRecords
#define MatchTransferRecordFormat target_021deaa8
#define ParseTransferRecordNumber target_021dea28
#define MemCopyAsm target_020956d8
#define GetTransferContext_020263b8 target_020263b8
#define ParseAndCheckTransferDateAt0A target_022015a0
#define ParseAndCheckTransferDateAt15 target_022016b0
#define SetTransferRecordCountMax100 target_021f0938
#define SetTransferRecordCountMax30 target_021f0a5c
#define SetTransferRecordLength target_021f0cb0
#define RequestTransferRecordsAndSetCallback target_021eb1cc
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
struct Entry {
  signed char tag;
  u8 prefix[5], body[170];
};
extern "C" {
extern u8 *target_021a2b90;
extern u8 target_02203bb0[], target_02203bc8[], target_02203bf8[];
int GetTransferContext_020263b8(), MatchTransferRecordFormat(Entry *, u8 *), ParseTransferRecordNumber(u8 *),
    ParseAndCheckTransferDateAt0A(u8 *, Entry *), ParseAndCheckTransferDateAt15(u8 *, Entry *);
void MemCopyAsm(Entry *, Entry *, int), SetTransferRecordCountMax100(u8 *, int),
    SetTransferRecordCountMax30(u8 *, int), SetTransferRecordLength(u8 *, int, int),
    RequestTransferRecordsAndSetCallback(u8 *);
}

extern "C" void ReadTaggedTransferRecords(u8 *s) {
  GetTransferContext_020263b8();
  int count = *(int *)(target_021a2b90 + 0x1044);
  int selected = 0;
  for (int i = 0; i < count; i++) {
    Entry *entry = ((Entry *)(target_021a2b90 + 0x1048)) + i;
    switch (entry->tag) {
    case 'W':
      if (MatchTransferRecordFormat(entry, target_02203bb0)) {
        MemCopyAsm(entry, ((Entry *)(target_021a2b90 + 5584)), 176);
        SetTransferRecordCountMax100(
            s, ParseTransferRecordNumber(((Entry *)(target_021a2b90 + 5584))->body));
      }
      break;
    case 'F':
      if (MatchTransferRecordFormat(entry, target_02203bc8)) {
        MemCopyAsm(entry, ((Entry *)(target_021a2b90 + 5768)), 176);
        SetTransferRecordCountMax30(
            s, ParseTransferRecordNumber(((Entry *)(target_021a2b90 + 5768))->body));
      }
      break;
    case 'T':
      if (selected < 2 && MatchTransferRecordFormat(entry, target_02203bf8) &&
          ParseAndCheckTransferDateAt0A(s, entry) && ParseAndCheckTransferDateAt15(s, entry)) {
        MemCopyAsm(
            entry, (((Entry *)(target_021a2b90 + 0x1a64)) + selected), 176);
        SetTransferRecordLength(
            s, selected,
            ParseTransferRecordNumber(
                (((Entry *)(target_021a2b90 + 0x1a64)) + selected)->body));
        *(int *)(target_021a2b90 + 0x1738) = ++selected;
      }
      break;
    }
  }
  RequestTransferRecordsAndSetCallback(s);
}
