/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundEditorPromptWindow ov018_021e4f90_usa_graphics_arguments
#define GetMessageString target_0200c3cc_a4
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptPositions_02038a28 target_02038a28
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define StopPlaybackAndShowControl target_021e7670
#define DrawPromptWindowFrame target_021ea640
#define IsAnimationFinished target_02047940
#define _s32_div_f target_020b3f68
#define DynamicCast target_020b6384
#define ToggleSoundSubPanel target_021e68f0
#define SetMasterVolume target_0200620c
#define CopyTilemapRectangle target_0200906c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define StartSoundStreamIfInactive target_020183a4
#define InitTempoTiming target_020346e8
#define AnimatePromptTextFromTable target_02037cf8
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define UpdatePlayheadSprites target_021eb160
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_02207820;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_020c0b60;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s32 target_021a2c40;
s32 IsAnimationFinished();
s32 _s32_div_f();
s32 DynamicCast();
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32);
void * ToggleSoundSubPanel();
void SetMasterVolume();
void CopyTilemapRectangle();
void SetSpriteAnimationIndex();
void SetControlVisibility();
void SetEntryAnimation();
void StartSoundStreamIfInactive();
void InitTempoTiming();
void ActivateButtonAndPlaySound();
void AnimatePromptTextFromTable();
void ConfigurePromptPositions_02038a28();
void SetSoundEditorPanelFlags_021e6f48();
void StopPlaybackAndShowControl();
void CopyTrackSettingsFromEditor();
void PlaySoundEditorOpenCloseSound();
void DrawPromptWindowFrame();
void UpdatePlayheadSprites();

void ShowSoundEditorPromptWindow(void *arg0, void *arg1) {
    Copy2 local_20_2;
    Copy2 local_18_2;
    s32 outgoing_14;
    s32 outgoing_10;
    s32 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;




    s32 temp_r2;
    s8 *temp_r2_2;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B778), 1, outgoing_0);
    M2C_FIELD(arg0, Copy2 *, 0x94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    if (M2C_FIELD(arg0, u8 *, 0x2B778) == 0) {
        if (target_021a2c24 == 1) {
            StopPlaybackAndShowControl(arg0);
            return;
        }
        (*(s32 *)&local_18_2.word[0]) = M2C_FIELD(&target_02207820, s32 *, 0x370);
        (*(s32 *)&local_18_2.word[1]) = M2C_FIELD(&target_02207820, s32 *, 0x374) - 0x70;
        (*(s32 *)&local_20_2.word[0]) = M2C_FIELD(&target_02207820, s32 *, 0x1B0);
        temp_r2 = M2C_FIELD(&target_02207820, s32 *, 0x1B4) - 0x70;
        (*(s32 *)&local_20_2.word[1]) = temp_r2;
        temp_r2_2 = GetMessageString(&target_021a2760, 0x120008, temp_r2, M2C_FIELD(&target_02207820, s32 *, 0x1B0));
        outgoing_0 = (*(s32 *)&local_20_2.word[0]);
        outgoing_4 = (*(s32 *)&local_20_2.word[1]);
        outgoing_8 = (*(s32 *)&local_18_2.word[0]);
        outgoing_c = (*(s32 *)&local_18_2.word[1]);
        outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
        outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
        ConfigurePromptPositions_02038a28(arg0, arg0 + 0x24FC, (s32) temp_r2_2, 0x300, local_20_2, local_18_2, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        if (M2C_FIELD(arg0, s16 *, 0x26C2) != 3) {
            DrawPromptWindowFrame(arg0);
        }
        SetSoundEditorPanelFlags_021e6f48(arg0, 1);
        SetControlVisibility(arg0 + 0x4924, 0);
    }
}
