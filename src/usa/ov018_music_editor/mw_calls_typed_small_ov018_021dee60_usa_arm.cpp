/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicWidgetPosition ov018_021dee60_usa_call
#define RestartPickerDemo ov018_021df454_usa_body
#define DestructInstrumentPicker ov018_021e0a34_usa_call
#define HideNoteEditorHelp ov018_021e262c_usa_call
#define ShowNoteEditorHelp ov018_021e2674_usa_call
#define ShowSoundPanelButtonSlot18 ov018_021e26bc_usa_call
#define ShowSoundPanelButtonSlot19 ov018_021e26f4_usa_call
#define PressSoundPanelTrackList ov018_021e6cac_usa_call
#define GetTouchYInMusicWidget ov018_021e6d90_usa_call
#define ReturnToScoreFromPrompt ov018_021e7714_usa_call
#define ReturnToScoreFromPromptB ov018_021e7868_usa_call
#define KeepMusicSettings ov018_021e7a1c_usa_call
#define SwapNotes ov018_021e81bc_usa_body
#define DoNothing_021e8f00 ov018_021e8f00_usa_call
#define ForgetTouchedKey ov018_021e8f1c_usa_body
#define SetControlVisibility target_0200ea20
#define DestructImageBuffer target_01ff81fc
#define __cxa_vec_cleanup target_020b6020
#define SetMotionReverse target_0200ee2c
#define ConfigureScoreWindow target_021ea214
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define DestructSoundPlayer target_02005b70
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define ReturnMessageBar target_02039864
#define HandleSoundPanelListTouch target_021e6d0c
#define gTouchInput target_020c97d8
#define DestructDisplayContainerBase target_02011b80
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SlideHelpTextIn target_02039834
#define SlideHelpTextOut target_0203984c
#define ShowDefaultBarText target_02039548
#define PlaySoundEffect target_02005ba4
#define GetTouchHistoryEntry target_02005950
#define MI_CpuCopy8 target_020956d8
#define MarkNoteEditorEdited target_021e9834
#define UpdateTrackIndicatorSprite target_021eb0cc
/* NAMES END */
#include "wwdiy/music_editor.h"
#include "wwdiy/scene.h"

extern "C" {
extern unsigned char gTouchInput[];
void DestructSoundPlayer(void *);
void DestructSprite(void *);
void DestructImageBuffer(void *);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)(void *));
void DestructDisplayContainer(void *);
void DestructDisplayContainerBase(void *);
void SetControlVisibility(void *, int);
void SetMotionReverse(void *, int);
void SetSpriteAnimationIndex(void *, int);
void SetEntryAnimation(MusicWidget *, int, int);
void SlideHelpTextIn(void *scene);
void SlideHelpTextOut(void *scene);
void ReturnMessageBar(void *scene);
void ShowDefaultBarText(void *scene);
void PlaySoundEffect(MusicSound *, int);
unsigned short *GetTouchHistoryEntry(void *touch, int index);
void MI_CpuCopy8(const void *source, void *destination, unsigned size);
void HandleSoundPanelListTouch(NoteEditor *editor, MusicWidget *area);
void ConfigureScoreWindow(NoteEditor *editor);
void SetSoundEditorPanelFlags_021e6f48(NoteEditor *editor, int locked);
void MarkNoteEditorEdited(NoteEditor *editor);
void UpdateTrackIndicatorSprite(NoteEditor *editor);
}

#define SOUND_SCROLL 5
#define ANIM_PANEL_LIST_PRESSED 0x111

/* Moves a sprite. */
extern "C" void SetMusicWidgetPosition(volatile MusicWidget *widget, short x, short y) {
  widget->x = x;
  widget->y = y;
}

/* Starts the instrument picker's demo phrase again from its first step and
 * restarts the timers of both of its pages. */
extern "C" void RestartPickerDemo(MusicInstrumentPicker *picker) {
  picker->demoStep = 0;
  picker->list380.time = 0;
  picker->list3DD8.time = 0;
}

/* Destructor of the instrument, volume and pan picker, a member of both
 * music scenes. */
extern "C" MusicInstrumentPicker *DestructInstrumentPicker(MusicInstrumentPicker *picker) {
  DestructSoundPlayer(&picker->sounds[4]);
  __cxa_vec_cleanup(picker->sounds, 4, sizeof(MusicSound), DestructSoundPlayer);
  __cxa_vec_cleanup(picker->widgets3EB0, 47, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&picker->list3DD8);
  __cxa_vec_cleanup(picker->widgets458, 40, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&picker->list380);
  __cxa_vec_cleanup(picker->images[PICKER_DRUM_PREVIEWS], 14, sizeof(picker->images[0]), DestructImageBuffer);
  DestructImageBuffer(picker->images[PICKER_DRUM_ICONS]);
  DestructImageBuffer(picker->images[PICKER_INSTRUMENT_ICONS]);
  DestructImageBuffer(picker->images[PICKER_ICON_BUFFER]);
  DestructDisplayContainerBase(picker);
  return picker;
}

/* Scene virtual slots 16 and 17 of the note editor, a pair: the first puts
 * the selected tool's icon (overview[52], [53]), the help text and the
 * message bar away and stops timed messages, the second brings them back.
 * Probably called around a lesson's script. */
extern "C" void HideNoteEditorHelp(NoteEditor *editor) {
  SetControlVisibility(&editor->overview[52], 0);
  SetMotionReverse(&editor->overview[53], 0);
  SlideHelpTextOut(editor);
  ReturnMessageBar(editor);
  ((SceneBase *)editor)->barTextAllowed = 0;
}

extern "C" void ShowNoteEditorHelp(NoteEditor *editor) {
  SetControlVisibility(&editor->overview[52], 1);
  SetMotionReverse(&editor->overview[53], 1);
  ShowDefaultBarText(editor);
  SlideHelpTextIn(editor);
  ((SceneBase *)editor)->barTextAllowed = 1;
}

/* Scene virtual slots 18 and 19 (the tutorial script's editor panel
 * command, SCRIPT_PANEL_SLOT_18 and _19): hide the sound panel's button
 * widgets314C[1] and play the motion of widgets314C[0] backwards or
 * forwards. */
extern "C" void ShowSoundPanelButtonSlot18(NoteEditor *editor) {
  editor->flag24C4 = 1;
  SetControlVisibility(&editor->widgets314C[1], 0);
  SetMotionReverse(&editor->widgets314C[0], 1);
}

extern "C" void ShowSoundPanelButtonSlot19(NoteEditor *editor) {
  editor->flag24C4 = 1;
  SetControlVisibility(&editor->widgets314C[1], 0);
  SetMotionReverse(&editor->widgets314C[0], 0);
}

/* Press handler of the sound panel's track list: starts the touch
 * (HandleSoundPanelListTouch) with a sound and the pressed picture. */
extern "C" void PressSoundPanelTrackList(NoteEditor *editor, MusicWidget *area) {
  HandleSoundPanelListTouch(editor, area);
  PlaySoundEffect(&editor->soundEffects, SOUND_SCROLL);
  SetSpriteAnimationIndex(&editor->panelWidgets[2].image, ANIM_PANEL_LIST_PRESSED);
}

/* The touch's y inside a widget, for entry `touch` of the touch
 * history. */
extern "C" int GetTouchYInMusicWidget(MusicWidget *widget, int touch) {
  short top = widget->touchTop;
  return (short)(GetTouchHistoryEntry(gTouchInput, touch)[1] - top);
}

/* Back to the score after a prompt or a picker: shows the play button
 * group's last widget again, sets the score window and lets the panels
 * react to touches. The first also draws the sound panel's button as
 * pressed while flag2B778 is set. */
extern "C" void ReturnToScoreFromPrompt(NoteEditor *editor) {
  SetControlVisibility(&editor->widgets44D4[3], 1);
  ConfigureScoreWindow(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 0);
  if ((unsigned char)editor->flag2B778 != 0)
    SetEntryAnimation(&editor->widgets314C[1], 1, 0);
}

extern "C" void ReturnToScoreFromPromptB(NoteEditor *editor) {
  SetControlVisibility(&editor->widgets44D4[3], 1);
  ConfigureScoreWindow(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 0);
}

/* Closes the song generator or the track settings and keeps the result,
 * probably (entry 59 of the note editor's table): back to the score, and
 * the pattern saved when they opened (backups[2]) becomes the undo
 * point. */
extern "C" void KeepMusicSettings(NoteEditor *editor) {
  editor->settingsOpen = 0;
  SetSoundEditorPanelFlags_021e6f48(editor, 0);
  SetControlVisibility(&editor->widgets44D4[3], 1);
  MI_CpuCopy8(&editor->backups[2], &editor->backups[0], sizeof(MusicPattern));
  MarkNoteEditorEdited(editor);
  ConfigureScoreWindow(editor);
  UpdateTrackIndicatorSprite(editor);
  ReturnMessageBar(editor);
}

/* Swaps two notes of a pattern. */
extern "C" void SwapNotes(volatile signed char *a, volatile signed char *b) {
  int first = *a;
  int second = *b;
  *a = second;
  *b = first;
}

/* An empty touch handler (entry 68 of the note editor's table). */
extern "C" void DoNothing_021e8f00(void) {
}

/* Release handler of the keyboard, probably: forgets the last key
 * touched, so that the same key sounds again. */
extern "C" void ForgetTouchedKey(NoteEditor *editor) {
  editor->lastTouchedNote = -1;
}
