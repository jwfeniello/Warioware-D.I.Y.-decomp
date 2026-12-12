/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenInstrumentPickerPrompt ov018_021e59b0_usa_ShowSoundSelectionPrompt
#define gMusicEditTrack target_021a2c48
#define IsEditedPatternLocked target_021ec084
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetWidgetTextFromTable target_02037c78
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define LoadUpperScoreBackground target_021ea640
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define ResetInstrumentPickerSprites target_021deb10
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback, target_02207820[];
extern u8 gMessageBank[];
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
int IsEditedPatternLocked(NoteEditor *), GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(NoteEditor *, MusicWidget *, int, int, int),
    SetWidgetTextFromTable(NoteEditor *, MusicWidget *, int),
    SetSelectionPromptLayout(NoteEditor *, int, int, int, int, int, int, int, int, MusicImage *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(NoteEditor *, MusicInstrumentPicker *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    LoadUpperScoreBackground(NoteEditor *), SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int);
void ResetInstrumentPickerSprites(MusicInstrumentPicker *);
}

#define EDIT_PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])

/* Opens the instrument picker for the edited track, unless the pattern is
 * locked (IsEditedPatternLocked): pickerValue starts at the track's instrument
 * (at most 47), the prompt text is message 0x12000a (0x120009 for the
 * rhythm track), handlers 48, 47, 96 and 45 come from the table, the
 * button's text entry is the instrument, or 48 + kit for the rhythm track
 * (whose kit sits in instrument[4], i.e. drum_kit), and the picker is
 * reset to the instrument. */
extern "C" void OpenInstrumentPickerPrompt(NoteEditor *editor,
                                                  MusicWidget *button) {
  if (IsEditedPatternLocked(editor))
    return;
  *(MemberCallbackRecord *)&editor->callback94 = gNoCallback;
  ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
  editor->pickerValue = (u8)EDIT_PATTERN.instrument[gMusicEditTrack];
  if (editor->pickerValue > MUSIC_INSTRUMENTS - 1)
    editor->pickerValue = MUSIC_INSTRUMENTS - 1;
  SetSelectionPromptLayout(editor, 1, 0, 30, 21, 7, 1, 18, 2, &editor->images[0],
                  GetMessageString(gMessageBank,
                                  gMusicEditTrack != MUSIC_RHYTHM_TRACK ? 0x12000a : 0x120009),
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
  ConfigurePromptWindow_0203812c(editor, &editor->picker, p48, p47, p96, p45);
  int instrument = (u8)EDIT_PATTERN.instrument[gMusicEditTrack];
  SetWidgetTextFromTable(editor, button, instrument + (gMusicEditTrack == MUSIC_RHYTHM_TRACK ? PICKER_RHYTHM_ICONS : 0));
  LoadUpperScoreBackground(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 1);
  editor->list43FC.flags &= ~128;
  editor->picker.instrument = instrument;
  ResetInstrumentPickerSprites(&editor->picker);
}
