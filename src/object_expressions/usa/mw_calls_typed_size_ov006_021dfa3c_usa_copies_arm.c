/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneTextEditorPrompt ov006_021dfa3c_usa_copies
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define LoadScreenTilemap target_02009380
#define gNoCallback target_020bfc00
#define gBgLayers target_021a0ad0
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
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gNoCallback;
extern M2C_UNK gScreens;
extern M2C_UNK target_021a0b20;
extern s32 gBgLayers;
extern s32 gMessageBank;
extern s32 target_021e2064;
extern s32 target_021e212c;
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
    M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) ((M2C_FIELD(&gScreens, s32 *, 0x138) & ~2) | 5);
    M2C_FIELD(&gScreens, s32 *, 0x10) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x10) | 4);
    LoadScreenTilemap(&target_021a0b20, &target_021e212c, 0, 0);
    LoadScreenTilemap(&gBgLayers, &target_021e2148, 0, 0);
    SetProfileControlsVisibility(arg0);
    SetControlVisibility(arg0 + 0x3010, 1);
    SetControlVisibility(arg0 + 0x4CB8, 1);
    SetControlVisibility(arg0 + 0x5070, 1);
    SetSpriteAnimationIndex(arg0 + 0x5138, 0x22);
    DrawPromptText((s32 *) arg0, arg0 + 0x24D8, GetMessageString(&gMessageBank, 0x180011));
    SetControlVisibility(arg0 + 0xC84, 1);
    CloseControlIfOpen(arg0 + 0xC84);
    object->field_cb0 = (u8) ((object->field_cb0 & ~1) | 1);
    ClearTopScreenTilemap(arg0);
    SeekControlAnimationToEnd(arg0 + 0xC84);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x180000));
    ActivateSceneTextEditor(arg0);
    OpenTextInputEditor(arg0 + 0x5514, arg0 + 0x10B73);
    M2C_FIELD(arg0, void (**)(s32), 0x10B5C) = PickRandomMessageFromBank55;
    DrawThreeSpriteLabels(arg0, arg0 + 0x10B73);
    ShowControlWithParams(arg0 + 0x5438, 1, 0x10, 1, 1U);
    {
        struct CopyPair32 { u32 first, second; };
        *(struct CopyPair32 *)&(object->field_54ec) = *(const struct CopyPair32 *)&(M2C_FIELD(&gNoCallback, s32 *, 0));
    }
}

