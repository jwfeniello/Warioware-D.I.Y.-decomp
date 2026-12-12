/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginPatternCopySelection ov018_021ef460_usa_ShowPatternSlotSelection_v0
#define gMusicSong target_021a2c1c
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define HideEditorPanelWithMotion target_02039864
#define RestartControlAnimation target_0200f274
#define DrawEditorPromptBackground target_02038ca0
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"
typedef MemberCallbackRecord CB;
/* A 0x170-byte widget; the palette field selects its colour set. */
struct W {
  u8 pad[0x164];
  unsigned short low : 12, palette : 4;
  u8 tail[10];
};
extern "C" {
extern CB target_0220a244[];
extern MusicSong *gMusicSong;
extern int target_021a2bfc;
void HideEditorPanelWithMotion(u8 *), RestartControlAnimation(u8 *, int), DrawEditorPromptBackground(u8 *, u8 *, int);
int IsSoundPatternInactive_021ed3c8(MusicSong *, int);
}

/* Pattern button of arrangement slot i (second set of slot widgets at 0xE66C). */
#define SLOT_BUTTON(editor, i) (((W *)((editor) + 0xe66c))[(i) + 25])

/* Starts copying a pattern: stores the selected arrangement slot
 * (target_021a2bfc) at editor+0x1C604 as the copy source, installs the
 * callback target_0220a244[31] (this adjusted by -112) at 0xEC, shows prompt
 * 0x16000D and colours the slot buttons: palette 1 for the source, 2 for
 * slots whose pattern IsSoundPatternInactive_021ed3c8 reports, 0 otherwise. */
extern "C" void BeginPatternCopySelection(u8 *editor, u8 *button) {
  ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
  HideEditorPanelWithMotion(editor);
  *(int *)(editor + 0x1c604) = target_021a2bfc;
  RestartControlAnimation(editor + 0x38, 8);
  CB cb = target_0220a244[31];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(editor + 0xec) = cb;
  editor[0x58] |= 0x80;
  DrawEditorPromptBackground(editor, editor + 0x24d8, GetMessageString(gMessageBank, 0x16000d));
  /* gMusicSong is re-read through a volatile access to match. */
  for (int i = 0; i < (u8)(*(MusicSong *volatile *)&gMusicSong)->pattern_slots; ++i) {
    if (i == *(int *)(editor + 0x1c604))
      SLOT_BUTTON(editor, i).palette = 1;
    else if (IsSoundPatternInactive_021ed3c8(gMusicSong, i))
      SLOT_BUTTON(editor, i).palette = 2;
    else
      SLOT_BUTTON(editor, i).palette = 0;
  }
}
