typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

PlaySoundEffect();
SetControlVisibility();
SetEntryAnimation();
InitBlankMusicPattern();
InitTempoTiming();
ShowButtonStateAndPlaySound();
SetPromptLayout();
RestoreSoundControlGrid();
RefreshArrangementBarImages();
UpdatePlaybackTimeDigits();
UpdateSongLengthTimeDigits();
SaveSongUndoSnapshot();
NotifyArrangementPattern();
SetArrangementMode();
SelectArrangementSlot();
BuildSoundPatternBeatMasks();
extern u8 gMessageBank[];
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
    NotifyArrangementPattern(scene, gArrangementSelectedSlot);
    UpdateSongLengthTimeDigits(scene);
    UpdatePlaybackTimeDigits(scene);
    SetControlVisibility(&scene->usedSlotMenu, 0);
    SetControlVisibility(&scene->blankSlotMenu, 1);
    scene->listA834.flags &= ~0x80;
    PlaySoundEffect(&scene->soundEffects, 0x24);
}

/* Button handler: lays out a selection prompt with message 0x160009
 * ("Track Settings") and
 * restores the sound control grid. */
/* Older version, not used by the build: the current source of this function is src/usa/ov018_music_editor/open_sound_control_selection_prompt_021f1c64.c. */
void OpenSoundControlSelectionPrompt_021f1c64(ArrangementScene *scene, s32 button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    SetPromptLayout(scene, 1, 0, 0x1E, 0x15, 9, 2, 0xC, 2, &scene->images[0],
                             GetMessageString(gMessageBank, 0x160009), 0x220, 0, 1, 2, 0xB, 0xC);
    RestoreSoundControlGrid(scene);
}
