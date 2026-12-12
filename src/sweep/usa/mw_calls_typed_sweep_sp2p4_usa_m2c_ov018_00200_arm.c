/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchSelectedSoundTrack ov018_021efac8_usa_m2c_sweep_sp2p4_byte
#define RefreshSoundPatternArrangement_021efb48 ov018_021efb48_usa_m2c_sweep_sp2p4_byte
#define OpenSoundControlSelectionPrompt_021f1c64 ov018_021f1c64_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define InitTrackEntries target_0202e688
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
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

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
extern s32 target_021a2bfc;
extern void *gMusicSong;
s32 GetMessageString();

void SwitchSelectedSoundTrack(void *arg0) {
    s32 temp_r1;

    SetEntryAnimation((target_021a2bfc * 0x170) + (((void *)arg0) + 0xE66C), 0, 0);
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x1C604);
    target_021a2bfc = temp_r1;
    SelectArrangementSlot(arg0, temp_r1, 0);
    InitTempoTiming(((void *)arg0) + 0x1C5E4, target_021a2bfc << 5);
    SetSoundEditorMode(arg0, 0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void RefreshSoundPatternArrangement_021efb48(void *arg0) {
    SaveSongUndoSnapshot();
    InitTrackEntries((target_021a2bfc * 0x114) + (s32) (gMusicSong + 7));
    BuildSoundPatternBeatMasks(arg0);
    RefreshArrangementBarImages(arg0);
    DoNothing_021f5ba0(arg0, target_021a2bfc);
    UpdateSongLengthTimeDigits(arg0);
    UpdatePlaybackTimeDigits(arg0);
    SetControlVisibility(((void *)arg0) + 0xB844, 0);
    SetControlVisibility(((void *)arg0) + 0xBD6C, 1);
    M2C_FIELD(arg0, u8 *, 0xA854) = (u8) (M2C_FIELD(arg0, u8 *, 0xA854) & ~0x80);
    PlaySoundEffect(((void *)arg0) + 0x25A0, 0x24);
}

void OpenSoundControlSelectionPrompt_021f1c64(void *arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    SetSelectionPromptLayout(arg0, 1, 0, 0x1E, 0x15, 9, 2, 0xC, 2, ((void *)arg0) + 0x2500, GetMessageString(&gMessageBank, 0x160009), 0x220, 0, 1, 2, 0xB, 0xC);
    RestoreSoundControlGrid(arg0);
}

