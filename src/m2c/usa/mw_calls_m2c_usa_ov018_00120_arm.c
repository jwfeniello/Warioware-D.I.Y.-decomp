/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptWindowFrame ov018_021ea640_usa_m2c
#define OpenScriptTextWindow ov018_021ebde8_usa_m2c
#define ResetTrackPan ov018_021ebd6c_usa_m2c
#define InitScriptSubobject32BC ov018_021ec014_usa_m2c
#define CopyGraphicsDataToVram target_02008f1c
#define SndPlayerSetTrackPan target_0208c3d0
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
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
extern s32 gMusicEditTrack;

void DrawPromptWindowFrame(void *arg0) {
    if (gMusicEditTrack != 4) {
        CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(arg0, s32 *, 0x2528), 0, (s32) M2C_FIELD(arg0, u16 *, 0x252C));
        return;
    }
    CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(arg0, s32 *, 0x253C), 0, (s32) M2C_FIELD(arg0, u16 *, 0x2540));
}

void OpenScriptTextWindow(s32 arg0) {
    SetControlVisibility(arg0 + 0x4924);
}

void ResetTrackPan(s32 arg0, s32 arg1) {
    if (arg1 != 4) {
        SndPlayerSetTrackPan(arg0 + 0x2348C + (arg1 * 8), 0xFFFF);
        return;
    }
    SndPlayerSetTrackPan(arg0 + 0x234AC, 0xFFFF);
}

void InitScriptSubobject32BC(s32 arg0) {
    SeekControlAnimationToEnd(arg0 + 0x32BC);
}

