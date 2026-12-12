/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginPatternCopySelection ov018_021ef460_usa_ShowPatternSlotSelection_v0
#define gMusicSong target_021a2c1c
#define gArrangementSelectedSlot target_021a2bfc
#define HideEditorPanelWithMotion target_02039864
#define RestartControlAnimation target_0200f274
#define DrawEditorPromptBackground target_02038ca0
#define IsPatternInUse target_021ed3c8
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern MusicSong *gMusicSong;
extern int gArrangementSelectedSlot; /* selected slot */
void HideEditorPanelWithMotion(ArrangementScene *), RestartControlAnimation(void *, int),
    DrawEditorPromptBackground(ArrangementScene *, u8 *, int);
int IsPatternInUse(MusicSong *, int);
}

/* Colour sets of the slot bars while choosing a copy target. */
#define BAR_PALETTE_NORMAL 0
#define BAR_PALETTE_SOURCE 1
#define BAR_PALETTE_USED 2

/* Bar of slot i. The widget array is reached through a byte-pointer cast:
 * scene->widgets[ARRANGE_SLOT_WIDGETS + i] folds the field offset into the
 * base and compiles differently. */
#define SLOT_BAR(scene, i) \
  (((MusicWidget *)(u8 *)(scene)->widgets)[ARRANGE_SLOT_WIDGETS + (i)])

/* Starts copying a pattern: stores the selected slot (gArrangementSelectedSlot) in
 * selectSlot as the copy source, installs table callback 31 in callbackEC,
 * shows prompt 0x16000D and colours the slot bars: palette 1 for the
 * source, 2 for slots whose pattern is in use (IsSoundPatternInactive
 * returns 1 for every non-blank pattern), 0 otherwise. The prompt
 * functions take byte pointers (prompt_positions.h), hence the casts. */
extern "C" void BeginPatternCopySelection(ArrangementScene *scene, MusicWidget *button) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)button, 0, 1, 0);
  HideEditorPanelWithMotion(scene);
  scene->selectSlot = gArrangementSelectedSlot;
  RestartControlAnimation(&scene->vtable38, 8);
  MemberCallbackRecord cb = target_0220a244[31];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&scene->callbackEC = cb;
  scene->flags58 |= 0x80;
  DrawEditorPromptBackground(scene, scene->image24D8,
                             GetMessageString(gMessageBank, 0x16000d));
  /* gMusicSong is re-read through a volatile access; a plain read compiles
   * differently. */
  for (int i = 0; i < (u8)(*(MusicSong *volatile *)&gMusicSong)->pattern_slots; ++i) {
    if (i == scene->selectSlot)
      SLOT_BAR(scene, i).palette = BAR_PALETTE_SOURCE;
    else if (IsPatternInUse(gMusicSong, i))
      SLOT_BAR(scene, i).palette = BAR_PALETTE_USED;
    else
      SLOT_BAR(scene, i).palette = BAR_PALETTE_NORMAL;
  }
}
