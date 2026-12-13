/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSongEditorAfterTransfer_021ed4a0 ov018_021ed4a0_usa_RestoreSongEditorAfterTransfer_v0
#define gMusicSong target_021a2c1c
#define gArrangementOwnSong target_021a2bf8
#define SetControlVisibility target_0200ea20
#define gArrangementHighlightedSlot target_021a2bf4
#define gArrangementSelectedSlot target_021a2bfc
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gShopGameSong target_021b167e
#define gShopRecordSong target_021a5e24
#define GetMessageString target_0200c3cc
#define IsValidArchiveHeader target_0202da58
#define CopySoundRecord target_02031e70
#define SetEntryAnimation target_02011960
#define MoveArrangementPlaybackToSlot target_021f6550
#define SelectArrangementSlot target_021f6df4
#define gNoCallback target_020bfc00
#define IsPatternInUse target_021ed3c8
#define ShowPromptSingleA target_02038514
#define MemCopyAsm target_020956d8
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define DrawEditorPromptBackground target_02038ca0
#define SizePromptToText target_020388fc
#define PlaySoundEffect target_02005ba4
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define SeekKeyframeToEnd target_0200d3d8
#define InitSongArrangementScene target_021ed9a0
#define ResetArrangementPlaybackView target_021f5fec
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdateTempoIndexDigits target_021f3698
#define SetArrangementMode target_021f66a4
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
#include "wwdiy/music_editor.h"

/* The scene as the member-function pointers of the table at 0220a244 see
 * it: the callback receiver is the base at 0x38. */
struct Receiver { u8 base[56]; };
struct Parent { int entry; };
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Binding gNoCallback;          /* empty callback */
extern Action target_0220a244[];         /* the arrangement scene's callback table */
extern u8 target_021a2b6b, *target_021a2c08, *target_021a2c20;
extern MusicSong *gArrangementOwnSong, *gMusicSong;
extern u8 gMessageBank[], gSaveWorkBuffer[], gShopGameSong[], gShopRecordSong[], gSaveManagerHigh[],
    gSaveManager[];
extern int gArrangementHighlightedSlot;              /* highlighted slot in mode 5 */
extern int gArrangementSelectedSlot;              /* selected slot */
u8 *GetMessageString(u8 *, int);
int IsValidArchiveHeader(u8 *), IsPatternInUse(MusicSong *, int);
void ShowPromptSingleA(ArrangementScene *, Binding, Binding),
    MemCopyAsm(void *source, void *destination, unsigned size),
    CopySoundRecord(MusicSong *, u8 *, int, int), ClearAndInitRecord_0202e7c0(u8 *),
    DrawEditorPromptBackground(ArrangementScene *, u8 *, u8 *),
    SizePromptToText(ArrangementScene *, MusicImage *, u8 *, int, int, int, int, int),
    SetEntryAnimation(MusicWidget *, int, int), SetControlVisibility(MusicWidget *, int),
    PlaySoundEffect(MusicSound *, int), UpdateAnimationTimer(u8 *), SetSpriteAnimationIndex(u8 *, int),
    SeekKeyframeToEnd(u8 *), InitSongArrangementScene(ArrangementScene *), ResetArrangementPlaybackView(ArrangementScene *),
    MoveArrangementPlaybackToSlot(ArrangementScene *, int), SelectArrangementSlot(ArrangementScene *, int, int),
    UpdateSongLengthTimeDigits(ArrangementScene *), UpdateTempoIndexDigits(ArrangementScene *),
    SetArrangementMode(ArrangementScene *, int);
}

#define RECORD_SONG_OFFSET 0x100   /* a record's song is at +0x100 */
#define ANIM_UNDO_AVAILABLE 0x192  /* undo button (widgetsCADC[0]) */

/* Sets up the song arrangement screen again after a transfer. If
 * target_021a2b6b is set (cleared here in most paths) and the record at
 * gSaveWorkBuffer has a valid header, either (data_021cad24 + 0xB0C == 0)
 * saves the song gArrangementOwnSong as the undo song, applies CopySoundRecord
 * with the record data at gShopGameSong, clears that record and shows
 * prompt 0x160002 with the undo button lit, or (otherwise) switches to the
 * song at gShopRecordSong in ARRANGE_HIGHLIGHTING and highlights the first
 * slot whose pattern is in use. Without a valid record, gMusicSong goes
 * back to gArrangementOwnSong. */
extern "C" void RestoreSongEditorAfterTransfer_021ed4a0(ArrangementScene *scene) {
  s32 chooseSlot;
  s32 found;
  s32 showPrompt;
  s32 slot;

  chooseSlot = 0;
  scene->otherSongShown = 0;
  showPrompt = 0;
  if (target_021a2b6b != 0) {
    u8 *record;
    if (*(s32 *)(gSaveManagerHigh + 0xB0C) == 0) {
      record = gSaveWorkBuffer;
      if (IsValidArchiveHeader(record) != 0) {
        MemCopyAsm(gArrangementOwnSong, scene->undoSong, sizeof(MusicSong));
        scene->undoAvailable = 1;
        CopySoundRecord(gArrangementOwnSong, gShopGameSong, 0, gArrangementSelectedSlot);
        target_021a2c20 = target_021a2c08;
        gMusicSong = gArrangementOwnSong;
        target_021a2b6b = 0;
        scene->mode = ARRANGE_NORMAL;
        showPrompt = 1;
        ClearAndInitRecord_0202e7c0(record);
      } else {
        target_021a2c20 = target_021a2c08;
        gMusicSong = gArrangementOwnSong;
        target_021a2b6b = 0;
        scene->mode = ARRANGE_NORMAL;
      }
    } else if (IsValidArchiveHeader(record = gSaveWorkBuffer) != 0) {
      scene->mode = ARRANGE_HIGHLIGHTING;
      target_021a2c20 = record;
      gMusicSong = (MusicSong *)gShopRecordSong;
      gArrangementHighlightedSlot = 0;
      chooseSlot = 1;
    } else {
      target_021a2c20 = target_021a2c08;
      gMusicSong = gArrangementOwnSong;
      target_021a2b6b = 0;
      scene->mode = ARRANGE_NORMAL;
    }
  } else {
    target_021a2c08 = 0;
    gArrangementOwnSong = 0;
    if (gMusicSong == 0) {
      target_021a2c20 = *(u8 **)(gSaveManagerHigh + 0xb2c);
      gMusicSong = (MusicSong *)(*(u8 **)(gSaveManagerHigh + 0xb2c) + RECORD_SONG_OFFSET);
    }
  }
  InitSongArrangementScene(scene);
  ResetArrangementPlaybackView(scene);
  MoveArrangementPlaybackToSlot(scene, gArrangementSelectedSlot);
  SelectArrangementSlot(scene, gArrangementSelectedSlot, 1);
  UpdateSongLengthTimeDigits(scene);
  UpdateTempoIndexDigits(scene);
  if (chooseSlot != 0) {
    SetArrangementMode(scene, ARRANGE_HIGHLIGHTING);
    DrawEditorPromptBackground(scene, scene->image24D8, GetMessageString(gMessageBank, 0x16000C));
    SeekKeyframeToEnd(scene->object0C84 + 0x24 /* its motion */);
    found = 0;
    gArrangementHighlightedSlot = 0;
    for (slot = 0; slot < (u8)gMusicSong->pattern_slots; slot++) {
      /* gMusicSong is re-read through a volatile access to match. */
      if (IsPatternInUse(*(MusicSong *volatile *)&gMusicSong, slot) != 0) {
        found = 1;
        gArrangementHighlightedSlot = slot;
        break;
      }
    }
    SetEntryAnimation(&scene->widgets[gArrangementSelectedSlot], 0, 0);
    MoveArrangementPlaybackToSlot(scene, gArrangementHighlightedSlot);
    SelectArrangementSlot(scene, gArrangementHighlightedSlot, 1);
    SetControlVisibility(&scene->widgetsCE94[2], 0);
    SetControlVisibility(&scene->widgetsCE94[3], 0);
    if (found == 0) {
      SetControlVisibility(&scene->widgetsC724[0], 0);
      SetControlVisibility(&scene->widgetsCE94[10], 0);
      SetControlVisibility(&scene->widgets[ARRANGE_PLAYHEAD], 0);
      SetControlVisibility(&scene->widgetsCE94[8], 0);
      SetControlVisibility(&scene->widgetsCE94[9], 0);
      SetControlVisibility(&scene->widgets[ARRANGE_PLAYHEAD - 1], 0);
      SetEntryAnimation(&scene->widgets[gArrangementHighlightedSlot], 0, 0);
    }
  } else if (showPrompt != 0) {
    SizePromptToText(scene, &scene->images[0], GetMessageString(gMessageBank, 0x160002), 0x220, 1U, 0xB, 0xC, 0x14);
    ShowPromptSingleA(scene, static_cast<Binding>(target_0220a244[83]), gNoCallback);
    PlaySoundEffect(&scene->soundEffects, 35);
    scene->listA834.flags |= 0x80;
    UpdateAnimationTimer(scene->widgetsCADC[0].motion);
    SetSpriteAnimationIndex(scene->widgetsCADC[0].image, ANIM_UNDO_AVAILABLE);
  }
  scene->shownTime = scene->timing.position;
}
