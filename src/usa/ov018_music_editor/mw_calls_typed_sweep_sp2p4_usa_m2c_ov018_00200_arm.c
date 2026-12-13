/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchSelectedSoundTrack ov018_021efac8_usa_m2c_sweep_sp2p4_byte
#define RefreshSoundPatternArrangement_021efb48 ov018_021efb48_usa_m2c_sweep_sp2p4_byte
#define OpenSoundControlSelectionPrompt_021f1c64 ov018_021f1c64_usa_m2c_sweep_sp2p4_byte
#define gArrangementSelectedSlot target_021a2bfc
#define SetControlVisibility target_0200ea20
#define InitBlankMusicPattern target_0202e688
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define ActivateButtonAndPlaySound target_02037bd4
#define SetPromptLayout target_02038880
#define RestoreSoundControlGrid target_021f1d08
#define RefreshArrangementBarImages target_021f3560
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSongLengthTimeDigits target_021f38f0
#define SaveSongUndoSnapshot target_021f4584
#define DoNothing_021f5ba0 target_021f5ba0
#define SetArrangementMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define BuildSoundPatternBeatMasks target_021f6f18
#define gMessageBank target_021a2760
#define gMusicSong target_021a2c1c
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

PlaySoundEffect();
SetControlVisibility();
SetEntryAnimation();
InitBlankMusicPattern();
InitTempoTiming();
ActivateButtonAndPlaySound();
SetPromptLayout();
RestoreSoundControlGrid();
RefreshArrangementBarImages();
UpdatePlaybackTimeDigits();
UpdateSongLengthTimeDigits();
SaveSongUndoSnapshot();
DoNothing_021f5ba0();
SetArrangementMode();
SelectArrangementSlot();
BuildSoundPatternBeatMasks();
extern M2C_UNK gMessageBank;
extern s32 gArrangementSelectedSlot; /* selected arrangement slot */
extern MusicSong *gMusicSong;
s32 GetMessageString();

/* Resets the cell widget of the selected slot, selects selectSlot, moves
 * the timing to its first step, returns to ARRANGE_NORMAL and clears bit 7
 * of flags58. */
void SwitchSelectedSoundTrack(ArrangementScene *scene) {
    s32 slot;

    SetEntryAnimation(&scene->widgets[gArrangementSelectedSlot], 0, 0);
    slot = scene->selectSlot;
    gArrangementSelectedSlot = slot;
    SelectArrangementSlot(scene, slot, 0);
    InitTempoTiming(&scene->timing, gArrangementSelectedSlot * MUSIC_STEPS);
    SetArrangementMode(scene, ARRANGE_NORMAL);
    scene->flags58 &= ~0x80;
}

/* Saves an undo snapshot, resets the pattern of the selected slot
 * (InitBlankMusicPattern) and redraws what depends on it: beat masks, bar
 * images, song length and playback time. Then hides the list at 0xB844,
 * shows the one at 0xBD6C, clears bit 7 of the flags of the list at 0xA834
 * and plays sound 0x24. */
void RefreshSoundPatternArrangement_021efb48(ArrangementScene *scene) {
    SaveSongUndoSnapshot();
    InitBlankMusicPattern(&gMusicSong->patterns[gArrangementSelectedSlot]);
    BuildSoundPatternBeatMasks(scene);
    RefreshArrangementBarImages(scene);
    DoNothing_021f5ba0(scene, gArrangementSelectedSlot);
    UpdateSongLengthTimeDigits(scene);
    UpdatePlaybackTimeDigits(scene);
    SetControlVisibility(&scene->usedSlotMenu, 0);
    SetControlVisibility(&scene->blankSlotMenu, 1);
    scene->listA834.flags &= ~0x80;
    PlaySoundEffect(&scene->soundEffects, 0x24);
}

/* Button handler: lays out a selection prompt with message 0x160009 and
 * restores the sound control grid. */
/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov018_usa_120_1_arm.c. */
void OpenSoundControlSelectionPrompt_021f1c64(ArrangementScene *scene, M2C_UNK button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    SetPromptLayout(scene, 1, 0, 0x1E, 0x15, 9, 2, 0xC, 2, &scene->images[0],
                             GetMessageString(&gMessageBank, 0x160009), 0x220, 0, 1, 2, 0xB, 0xC);
    RestoreSoundControlGrid(scene);
}
