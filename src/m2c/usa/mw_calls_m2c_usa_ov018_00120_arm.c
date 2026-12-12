/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptWindowFrame ov018_021ea640_usa_m2c
#define OpenScriptTextWindow ov018_021ebde8_usa_m2c
#define ResetTrackPan ov018_021ebd6c_usa_m2c
#define InitScriptSubobject32BC ov018_021ec014_usa_m2c
#define SndPlayerSetTrackPan target_0208c3d0
#define CopyGraphicsDataToVram target_02008f1c
#define SetControlVisibility target_0200ea20
#define SeekControlAnimationToEnd target_0200e360
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyGraphicsDataToVram();
 SeekControlAnimationToEnd();
 SetControlVisibility();
 SndPlayerSetTrackPan();
extern M2C_UNK target_021a0ad0;
extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */

/* Copies a graphics block (data, u16 size) into VRAM: the one at
 * editor + 0x2528 for a melodic track, 0x253C for the rhythm track. */
void DrawPromptWindowFrame(void *editor) {
    if (gMusicEditTrack != 4) {
        CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(editor, s32 *, 0x2528), 0, (s32) M2C_FIELD(editor, u16 *, 0x252C));
        return;
    }
    CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(editor, s32 *, 0x253C), 0, (s32) M2C_FIELD(editor, u16 *, 0x2540));
}

/* Calls SetControlVisibility on the control at editor + 0x4924 (the
 * visibility argument is not visible in this m2c output). */
void OpenScriptTextWindow(s32 editor) {
    SetControlVisibility(editor + 0x4924);
}

/* Calls SndPlayerSetTrackPan on the sound handle of `track` (8 bytes each
 * from editor + 0x2348C) for all sequence tracks (mask 0xFFFF). The rhythm
 * track's handle, 0x234AC, is the same address the formula gives. */
void ResetTrackPan(s32 editor, s32 track) {
    if (track != 4) {
        SndPlayerSetTrackPan(editor + 0x2348C + (track * 8), 0xFFFF);
        return;
    }
    SndPlayerSetTrackPan(editor + 0x234AC, 0xFFFF);
}

/* Seeks the animation of the control at editor + 0x32BC to its end. */
void InitScriptSubobject32BC(s32 editor) {
    SeekControlAnimationToEnd(editor + 0x32BC);
}
