/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginSoundControlEdit ov018_021eef6c_usa_BeginSoundControlEdit
#define gMessageBank target_021a2760
#define gMusicSong target_021a2c1c
#define IsSoundOptionFlag4Clear target_021f79c0
#define GetMessageString target_0200c3cc
#define GetAbsoluteX target_0200eed4
#define GetCurrentSoundSelectionByte target_021f78a0
#define GetTouchPosition target_020059b4
#define SetEntryAnimation target_02011960
#define SetPromptTextImmediate target_02039814
#define MemCopyAsm target_020956d8
#define PlaySoundEffect target_02005ba4
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 gMessageBank[], target_020c97d8[], *gMusicSong;
int IsSoundOptionFlag4Clear(u8 *, u8 *), GetMessageString(u8 *, int),
    GetAbsoluteX(u8 *), GetCurrentSoundSelectionByte(u8 *);
unsigned short *GetTouchPosition(u8 *);
void SetEntryAnimation(u8 *, int, int), SetPromptTextImmediate(u8 *, int),
    MemCopyAsm(u8 *, u8 *, int), PlaySoundEffect(u8 *, int);
}
extern "C" void BeginSoundControlEdit(u8 *editor,
                                                         u8 *control) {
  if (!IsSoundOptionFlag4Clear(editor, control))
    return;
  {
    MemberCallbackRecord p = {target_0220a244[22].functionAddress,
                              target_0220a244[22].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x74) = p;
  }
  {
    MemberCallbackRecord p = {target_0220a244[73].functionAddress,
                              target_0220a244[73].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  SetEntryAnimation(editor + 0xb6d4, 0, 1);
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x17000a));
  *(int *)(editor + 0x1c5d4) = GetAbsoluteX(control);
  *(int *)(editor + 0x1c5d8) = *GetTouchPosition(target_020c97d8);
  *(int *)(editor + 0x1c5dc) = -1;
  editor[0x1c5e0] = 0;
  editor[0x20a48] = GetCurrentSoundSelectionByte(editor);
  editor[0x2244b] = 1;
  MemCopyAsm(gMusicSong, editor + 0x20a64, 0x19e7);
  PlaySoundEffect(editor + 0x25a0, 56);
}
