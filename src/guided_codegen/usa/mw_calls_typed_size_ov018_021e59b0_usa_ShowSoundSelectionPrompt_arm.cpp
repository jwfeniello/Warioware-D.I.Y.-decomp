/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundSelectionPrompt_021e59b0 ov018_021e59b0_usa_ShowSoundSelectionPrompt
#define gMusicEditTrack target_021a2c48
#define IsSoundSlotEnabled target_021ec084
#define gMessageBank target_021a2760
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetWidgetTextFromTable target_02037c78
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define DrawPromptWindowFrame target_021ea640
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define ResetInstrumentPickerSprites target_021deb10
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_02207820[];
extern u8 gMessageBank[];
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
int IsSoundSlotEnabled(u8 *), GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    SetWidgetTextFromTable(u8 *, u8 *, int),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    DrawPromptWindowFrame(u8 *), SetSoundEditorPanelFlags_021e6f48(u8 *, int);
void ResetInstrumentPickerSprites(u8 *);
}

#define EDIT_PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])
#define SELECTION (*(int *)(editor + 0x2b76c)) /* current choice in the prompt */

/* Opens the instrument picker for the edited track, unless
 * IsSoundSlotEnabled: the selection starts at the track's instrument
 * (at most 47), the prompt text is message 0x12000a (0x120009 for the
 * rhythm track), and the picker's text entry is instrument, or 48 + kit for
 * the rhythm track (whose kit sits in instrument[4], i.e. drum_kit). */
extern "C" void ShowSoundSelectionPrompt_021e59b0(u8 *editor,
                                                            u8 *control) {
  if (IsSoundSlotEnabled(editor))
    return;
  *(MemberCallbackRecord *)(editor + 0x94) = target_020bfc00;
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SELECTION = (u8)EDIT_PATTERN.instrument[gMusicEditTrack];
  if (SELECTION > 47)
    SELECTION = 47;
  SetSelectionPromptLayout(editor, 1, 0, 30, 21, 7, 1, 18, 2, editor + 0x24e8,
                  GetMessageString(gMessageBank,
                                  gMusicEditTrack != 4 ? 0x12000a : 0x120009),
                  768, 4, 1, 2, 11, 12);
  MemberCallbackRecord p48, p47, p96, p45;
  p45 = target_02207820[45];
  p45.encodedThisAdjustment -= 112;
  p96 = target_02207820[96];
  p96.encodedThisAdjustment -= 112;
  p47 = target_02207820[47];
  p47.encodedThisAdjustment -= 112;
  p48 = target_02207820[48];
  p48.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, editor + 0x234b4, p48, p47, p96, p45);
  int selection = (u8)EDIT_PATTERN.instrument[gMusicEditTrack];
  SetWidgetTextFromTable(editor, control, selection + (gMusicEditTrack == 4 ? 48 : 0));
  DrawPromptWindowFrame(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 1);
  editor[0x441c] &= ~128;
  editor[0x2b728] = selection;
  ResetInstrumentPickerSprites(editor + 0x234b4);
}
