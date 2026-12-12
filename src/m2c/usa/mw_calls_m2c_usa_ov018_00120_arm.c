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
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 CopyGraphicsDataToVram();
 SeekControlAnimationToEnd();
 SetControlVisibility();
 SndPlayerSetTrackPan();
extern M2C_UNK target_021a0ad0;
extern s32 target_021a2c48;

void DrawPromptWindowFrame(void *arg0) {
    if (target_021a2c48 != 4) {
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

