/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenVolumePickerPrompt ov018_021e5be4_usa_ShowSoundSelectionPrompt
#define gNoCallback target_020bfc00
#define gMusicEditTrack target_021a2c48
#define IsEditedPatternLocked target_021ec084
#define gMessageBank target_021a2760
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetWidgetTextFromTable target_02037c78
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define LoadUpperScoreBackground target_021ea640
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SetControlPositionAndRefresh target_0200ef44
#define RefreshTrackVolumeSprite target_021eb2a8
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback, target_02207820[];
extern u8 gMessageBank[];
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
/* x and y of the volume option widgets in a 64-byte-per-widget layout
 * table. */
extern short target_0220839a[], target_0220839c[];
int IsEditedPatternLocked(NoteEditor *), GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(NoteEditor *, MusicWidget *, int, int, int), SetMusicSettingSpriteFrame107(NoteEditor *, int),
    SetWidgetTextFromTable(NoteEditor *, MusicWidget *, int),
    SetSelectionPromptLayout(NoteEditor *, int, int, int, int, int, int, int, int, MusicImage *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(NoteEditor *, MusicWidgetList *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    LoadUpperScoreBackground(NoteEditor *), SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int),
    SetControlPositionAndRefresh(MusicWidget *, short, short);
void RefreshTrackVolumeSprite(NoteEditor *);
}

#define EDIT_PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])
#define LAYOUT_SHORTS 32 /* 64 bytes per widget in the layout table */

/* Opens the volume picker for the edited track, unless the pattern is
 * locked (IsEditedPatternLocked). pickerValue starts at the track's volume
 * index 0-4; its option widget (volumePicker[2 + index]) gets the text
 * highlight, the cursor volumePicker[7] moves to that option's position
 * from the layout table, and the volume sprite is refreshed. Prompt text
 * is message 0x12000b in frame images[1], with handlers 44 and 90. */
extern "C" void OpenVolumePickerPrompt(NoteEditor *editor,
                                                  MusicWidget *button) {
  if (IsEditedPatternLocked(editor))
    return;
  *(MemberCallbackRecord *)&editor->callback94 = gNoCallback;
  ActivateButtonAndPlaySound(editor, button, 0, 0, 0);
  SetMusicSettingSpriteFrame107(editor, 1);
  int option =
      (u8)EDIT_PATTERN.volume[gMusicEditTrack] + 2;
  SetWidgetTextFromTable(editor, &editor->volumePicker[option], 0);
  editor->pickerValue =
      (u8)EDIT_PATTERN.volume[gMusicEditTrack];
  SetSelectionPromptLayout(editor, 6, 4, 20, 16, 8, 6, 16, 2, &editor->images[1],
                  GetMessageString(gMessageBank, 0x12000b), 768, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p1, p0;
  p0 = target_02207820[90];
  p0.encodedThisAdjustment -= 112;
  p1 = target_02207820[44];
  p1.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, &editor->volumePickerList, p1, p0, gNoCallback,
                  gNoCallback);
  LoadUpperScoreBackground(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 1);
  editor->list43FC.flags &= ~128;
  SetControlPositionAndRefresh(&editor->volumePicker[7], target_0220839a[option * LAYOUT_SHORTS],
                  target_0220839c[option * LAYOUT_SHORTS]);
  RefreshTrackVolumeSprite(editor);
}
