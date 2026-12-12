/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneTextEditorPrompt ov006_021dfa3c_usa_copies
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define LoadScreenTilemap target_02009380
#define Thunk_DestructMusicArrangeScene_021e212c target_021e212c
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define CloseControlIfOpen target_0200e4a4
#define ShowControlWithParams target_02012198
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define PickRandomMessageFromBank55 target_0203a7c8
#define OpenTextInputEditor target_0203b350
#define SetMenuMessageTextExpanded target_02043ae4
#define SetProfileControlsVisibility target_021e0dd8
#define ActivateSceneTextEditor target_021e1070
#define DrawThreeSpriteLabels target_021e1110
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


extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0b20;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021e2064;
extern s32 Thunk_DestructMusicArrangeScene_021e212c;
extern s32 target_021e2148;
s8 * GetMessageString(M2C_UNK *, s32);
u32 SeekControlAnimationToEnd(void *);
void LoadTwoResources(M2C_UNK *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void CloseControlIfOpen(void *);
void SetControlVisibility(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void DrawPromptText(M2C_UNK *, void *, s8 *);
void ClearTopScreenTilemap(void *);
void PickRandomMessageFromBank55(s32);
void OpenTextInputEditor(void *, void *);
void SetMenuMessageTextExpanded(void *, s32);
void SetProfileControlsVisibility(void *);
void ActivateSceneTextEditor(void *);
void DrawThreeSpriteLabels(void *, M2C_UNK *);

void ShowSceneTextEditorPrompt(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[3248];
        u8 field_cb0;
        u8 reserved_cb1[18491];
        s32 field_54ec;
        s32 field_54f0;
    };
    struct ObjectFields *object=(struct ObjectFields *)arg0;

    LoadTwoResources(&target_021e2064);
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) ((M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~2) | 5);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 4);
    LoadScreenTilemap(&target_021a0b20, &Thunk_DestructMusicArrangeScene_021e212c, 0, 0);
    LoadScreenTilemap(&target_021a0ad0, &target_021e2148, 0, 0);
    SetProfileControlsVisibility(arg0);
    SetControlVisibility(arg0 + 0x3010, 1);
    SetControlVisibility(arg0 + 0x4CB8, 1);
    SetControlVisibility(arg0 + 0x5070, 1);
    SetSpriteAnimationIndex(arg0 + 0x5138, 0x22);
    DrawPromptText((s32 *) arg0, arg0 + 0x24D8, GetMessageString(&target_021a2760, 0x180011));
    SetControlVisibility(arg0 + 0xC84, 1);
    CloseControlIfOpen(arg0 + 0xC84);
    object->field_cb0 = (u8) ((object->field_cb0 & ~1) | 1);
    ClearTopScreenTilemap(arg0);
    SeekControlAnimationToEnd(arg0 + 0xC84);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x180000));
    ActivateSceneTextEditor(arg0);
    OpenTextInputEditor(arg0 + 0x5514, arg0 + 0x10B73);
    M2C_FIELD(arg0, void (**)(s32), 0x10B5C) = PickRandomMessageFromBank55;
    DrawThreeSpriteLabels(arg0, arg0 + 0x10B73);
    ShowControlWithParams(arg0 + 0x5438, 1, 0x10, 1, 1U);
    {
        struct CopyPair32 { u32 first, second; };
        *(struct CopyPair32 *)&(object->field_54ec) = *(const struct CopyPair32 *)&(M2C_FIELD(&target_020bfc00, s32 *, 0));
    }
}

