/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchSelectedSoundTrack ov018_021efac8_usa_m2c_sweep_sp2p4_byte
#define RefreshSoundPatternArrangement_021efb48 ov018_021efb48_usa_m2c_sweep_sp2p4_byte
#define OpenSoundControlSelectionPrompt_021f1c64 ov018_021f1c64_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define InitTrackEntries target_0202e688
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSelectionPromptLayout target_02038880
#define RestoreSoundControlGrid target_021f1d08
#define RefreshArrangementBarImages target_021f3560
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSongLengthTimeDigits target_021f38f0
#define SaveSongUndoSnapshot target_021f4584
#define DoNothing_021f5ba0 target_021f5ba0
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define BuildSoundPatternBeatMasks target_021f6f18
#define gMessageBank target_021a2760
#define gMusicSong target_021a2c1c
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music.h"

PlaySoundEffect();
SetControlVisibility();
SetEntryAnimation();
InitTrackEntries();
InitTempoTiming();
ActivateButtonAndPlaySound();
SetSelectionPromptLayout();
RestoreSoundControlGrid();
RefreshArrangementBarImages();
UpdatePlaybackTimeDigits();
UpdateSongLengthTimeDigits();
SaveSongUndoSnapshot();
DoNothing_021f5ba0();
SetSoundEditorMode();
SelectArrangementSlot();
BuildSoundPatternBeatMasks();
extern M2C_UNK gMessageBank;
extern s32 target_021a2bfc; /* selected arrangement slot */
extern MusicSong *gMusicSong;
s32 GetMessageString();

#define SLOT_WIDGETS 0xE66C /* 0x170-byte widgets, one per arrangement slot */
#define WIDGET_SIZE 0x170

/* Resets the widget of the selected slot, selects the slot stored at
 * 0x1c604, moves the timing at 0x1c5e4 to its first step, sets mode 0 and
 * clears bit 7 of the byte at 0x58. */
void SwitchSelectedSoundTrack(u8 *scene) {
    s32 slot;

    SetEntryAnimation((target_021a2bfc * WIDGET_SIZE) + (scene + SLOT_WIDGETS), 0, 0);
    slot = *(s32 *)(scene + 0x1C604);
    target_021a2bfc = slot;
    SelectArrangementSlot(scene, slot, 0);
    InitTempoTiming(scene + 0x1C5E4, target_021a2bfc * MUSIC_STEPS);
    SetSoundEditorMode(scene, 0);
    scene[0x58] &= ~0x80;
}

/* Saves an undo snapshot, resets the pattern of the selected slot
 * (InitTrackEntries) and redraws what depends on it: beat masks, bar
 * images, song length and playback time. Then swaps the visibility of the
 * controls at 0xb844 and 0xbd6c and plays sound 0x24. */
void RefreshSoundPatternArrangement_021efb48(u8 *scene) {
    SaveSongUndoSnapshot();
    InitTrackEntries(&gMusicSong->patterns[target_021a2bfc]);
    BuildSoundPatternBeatMasks(scene);
    RefreshArrangementBarImages(scene);
    DoNothing_021f5ba0(scene, target_021a2bfc);
    UpdateSongLengthTimeDigits(scene);
    UpdatePlaybackTimeDigits(scene);
    SetControlVisibility(scene + 0xB844, 0);
    SetControlVisibility(scene + 0xBD6C, 1);
    scene[0xA854] &= ~0x80;
    PlaySoundEffect(scene + 0x25A0, 0x24);
}

/* Button handler: lays out a selection prompt with message 0x160009 and
 * restores the sound control grid. */
void OpenSoundControlSelectionPrompt_021f1c64(u8 *scene, M2C_UNK button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    SetSelectionPromptLayout(scene, 1, 0, 0x1E, 0x15, 9, 2, 0xC, 2, scene + 0x2500,
                             GetMessageString(&gMessageBank, 0x160009), 0x220, 0, 1, 2, 0xB, 0xC);
    RestoreSoundControlGrid(scene);
}
