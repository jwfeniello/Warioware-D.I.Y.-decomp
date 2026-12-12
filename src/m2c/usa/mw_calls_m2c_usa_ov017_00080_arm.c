/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallResetButtonAndStopSoundA ov017_021eb89c_usa_m2c
#define EnableGraphicsEditorLayerFlags ov017_021ecac0_usa_m2c
#define CallResetButtonAndStopSoundB ov017_021eb934_usa_m2c
#define ShowGraphicsEditorModePrompt ov017_021ecb2c_usa_m2c
#define SetPromptTextImmediate target_02039814
#define GetMessageString target_0200c3cc
#define ResetButtonAndStopSound target_021eb6fc
#define RefreshGraphicsEditorState target_021eca68
#define StopGraphicsEditorSoundsAndOpenPanel target_021f4fec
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


 SetPromptTextImmediate();
 ResetButtonAndStopSound();
 RefreshGraphicsEditorState();
 StopGraphicsEditorSoundsAndOpenPanel();
extern M2C_UNK target_021a2760;
extern s32 target_021a2c94;
s32 GetMessageString();

void CallResetButtonAndStopSoundA(void) {
    ResetButtonAndStopSound();
}

void EnableGraphicsEditorLayerFlags(void *arg0) {
    StopGraphicsEditorSoundsAndOpenPanel();
    if (target_021a2c94 == 1) {
        M2C_FIELD(arg0, u8 *, 0xBE2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xBE2C) & ~1) | 1);
        M2C_FIELD(arg0, u8 *, 0xBF9C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xBF9C) & ~1) | 1);
    }
    M2C_FIELD(arg0, u8 *, 0xE81C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xE81C) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xE98C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xE98C) & ~1) | 1);
}

void CallResetButtonAndStopSoundB(void) {
    ResetButtonAndStopSound();
}

void ShowGraphicsEditorModePrompt(void *arg0) {
    s16 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r0) {
    case 6:
        SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0xF0011));
        break;
    case 7:
        SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0xF0012));
        break;
    default:
        SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0xF0010));
        break;
    }
    RefreshGraphicsEditorState(arg0);
}

