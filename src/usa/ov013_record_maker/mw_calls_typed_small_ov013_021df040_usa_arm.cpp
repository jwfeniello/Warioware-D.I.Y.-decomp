/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordHome ov013_021df040_usa_call
#define SwitchRecordHomePage ov013_021e00a0_usa_call
#define FinishRecordNameEntry ov013_021e0b98_usa_call
#define CloseRecordNameKeyboard ov013_021e0cf0_usa_call
#define StopRecordPreviewVoices ov013_021e1984_usa_call
#define GetRecordPreviewSeconds ov013_021e1f3c_usa_call
#define SetControlVisibility target_0200ea20
#define gRecordHomeFolder target_021e4224
#define gRecordHomeScreenFile target_021e4260
#define PlaySoundEffect target_02005ba4
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define CopyWholeTilemap target_02008fac
#define ApplyRecordEditLock target_021e1684
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define _s32_div_f target_020b3f68
#define InitPreviewSceneDisplay target_021df0e0
#define SelectPreviewScenePage target_021e0110
#define SelectPreviewPageAndAnimate target_021e00c4
#define GetSpeedScaledValue target_021e2088
/* NAMES END */
#include "wwdiy/record_home.h"

extern "C" {
extern char gRecordHomeFolder[];  /* "Menu/RTH" */
extern char gRecordHomeScreenFile[];  /* "RTHB0.NSCR" */
void InitPreviewSceneDisplay(RecordHome *home);
void SelectPreviewScenePage(RecordHome *home);
void SelectPreviewPageAndAnimate(RecordHome *home);
void PlaySoundEffect(void *, int);
void SetControlVisibility(void *, int);
void SetRomDirectory(const char *directory);
void LoadScreenTilemap(BgLayer *, const char *file, int, int);
void CopyWholeTilemap(BgLayer *, int, void *);
void ApplyRecordEditLock(RecordHome *home);
void NNS_SndPlayerStopSeqByPlayerNo(int player, int fadeFrames);
int GetSpeedScaledValue(RecordHome *home);
int _s32_div_f(int, int);
}

#define TAB_SOUND 13
#define NAME_DONE_SOUND 8
#define TRACK_PLAYERS 4
#define FIRST_TRACK_PLAYER 11  /* sequence player of the song's track 0 */
#define DRUM_PLAYER 15

/* The scene's start: builds the two screens and shows the page the player
 * was on. */
extern "C" void StartRecordHome(RecordHome *home) {
  InitPreviewSceneDisplay(home);
  SelectPreviewScenePage(home);
}

/* Press handler of the page tabs (song and title): the tab sound, then the
 * chosen page. */
extern "C" void SwitchRecordHomePage(RecordHome *home) {
  PlaySoundEffect(&home->effectSound, TAB_SOUND);
  SelectPreviewPageAndAnimate(home);
}

/* Back from the title keyboard to the title page once a title was
 * entered: reloads the backgrounds the keyboard covered, shows the page's
 * lists again and plays the confirm sound. */
extern "C" void FinishRecordNameEntry(RecordHome *home) {
  SetControlVisibility(&home->keyboard, 0);
  SetRomDirectory(gRecordHomeFolder);
  LoadScreenTilemap(gBgLayers, gRecordHomeScreenFile, 0, 0);
  CopyWholeTilemap(gBgLayers, 0, home->pageBackgrounds[home->page]);
  SetControlVisibility(&home->pageTabGroup, 1);
  SetControlVisibility(&home->menuList, 1);
  SetControlVisibility(&home->titleList, 1);
  SetControlVisibility(&home->makeList, 0);
  SetControlVisibility(&home->editList, 0);
  SetControlVisibility(&home->nameList, 1);
  ApplyRecordEditLock(home);
  PlaySoundEffect(&home->effectSound, NAME_DONE_SOUND);
}

/* The same without the sound, when the keyboard is closed without a new
 * title. */
extern "C" void CloseRecordNameKeyboard(RecordHome *home) {
  SetControlVisibility(&home->keyboard, 0);
  SetRomDirectory(gRecordHomeFolder);
  LoadScreenTilemap(gBgLayers, gRecordHomeScreenFile, 0, 0);
  CopyWholeTilemap(gBgLayers, 0, home->pageBackgrounds[home->page]);
  SetControlVisibility(&home->pageTabGroup, 1);
  SetControlVisibility(&home->menuList, 1);
  SetControlVisibility(&home->titleList, 1);
  SetControlVisibility(&home->makeList, 0);
  SetControlVisibility(&home->editList, 0);
  SetControlVisibility(&home->nameList, 1);
  ApplyRecordEditLock(home);
}

/* Silences the record's preview at once: the sequence players of its four
 * tracks and of its drums. */
extern "C" void StopRecordPreviewVoices(RecordHome *) {
  for (int track = 0; track < TRACK_PLAYERS; ++track)
    NNS_SndPlayerStopSeqByPlayerNo(track + FIRST_TRACK_PLAYER, 0);
  NNS_SndPlayerStopSeqByPlayerNo(DRUM_PLAYER, 0);
}

/* The seconds the preview has played: its position divided by the song's
 * speed per frame, at 60 frames a second. */
extern "C" int GetRecordPreviewSeconds(RecordHome *home) {
  int speed = GetSpeedScaledValue(home);
  int frames = _s32_div_f(home->timing.position, speed);
  return _s32_div_f(frames, 60);
}
