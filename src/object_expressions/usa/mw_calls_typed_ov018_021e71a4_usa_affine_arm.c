/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitTrackInstrumentSelection ov018_021e71a4_usa_affine
#define gMusicEditTrack target_021a2c48
#define gMessageBank target_021a2760
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define ConfigureScoreTouchRegion target_021ea214
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gMessageBank;
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern s32 gMusicEditSong;
s8 * GetMessageString(M2C_UNK *, s32);
void SetPromptTextImmediate(void *, s32);
void CopySoundTrackIcon(void *, void *);
void UploadDrumPreviewTiles(void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void ConfigureScoreTouchRegion(void *);

void CommitTrackInstrumentSelection(void *arg0) {
    s32 var_r0;

    M2C_FIELD(((u8 *)(((gMusicEditPatternIndex * 0x114) + gMusicEditSong)) + (s32)(gMusicEditTrack)), s8 *, 0x111) = (s8) M2C_FIELD(arg0, s32 *, 0x2B76C);
    ConfigureScoreTouchRegion(arg0);
    CopySoundTrackIcon(arg0 + 0x234B4, arg0 + 0x359C);
    if (gMusicEditTrack == 4) {
        UploadDrumPreviewTiles(arg0 + 0x234B4);
    }
    if (gMusicEditTrack == 4) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    SetPromptTextImmediate(arg0, (s32) GetMessageString(&gMessageBank, var_r0 + 0x130040));
    SetSoundEditorPanelFlags_021e6f48(arg0, 0);
}

