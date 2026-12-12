/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenProfileSelection ov006_021deb38_usa_m2c_consensus_sweep_sp2p4_aggregate
#define OpenSceneTextInputPrompt ov006_021df89c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define LoadScreenTilemap target_02009380
#define ShowControlWithParams target_02012198
#define Thunk_DestructMusicArrangeScene_021e212c target_021e212c
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define CloseControlIfOpen target_0200e4a4
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define PickRandomMessageFromBank54 target_0203a708
#define OpenTextInputEditor target_0203b350
#define SetMenuMessageTextExpanded target_02043ae4
#define InitProfileSelectionSceneDisplay target_021debac
#define OpenProfileSelectionScreen target_021df47c
#define SetProfileControlsVisibility target_021e0dd8
#define ActivateSceneTextEditor target_021e1070
#define LoadSceneProfileNames target_021e1278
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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0b20;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021e2064;
extern s32 Thunk_DestructMusicArrangeScene_021e212c;
extern s32 target_021e2138;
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
void PickRandomMessageFromBank54(s32);
void OpenTextInputEditor(void *, void *);
void SetMenuMessageTextExpanded(void *, s32);
void InitProfileSelectionSceneDisplay(void *);
void OpenProfileSelectionScreen(void *, void *);
void SetProfileControlsVisibility(void *);
void ActivateSceneTextEditor(void *);
void LoadSceneProfileNames(void *);

void OpenProfileSelection(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x11BE4) = 5;
    LoadSceneProfileNames(arg0);
    InitProfileSelectionSceneDisplay(arg0);
    OpenProfileSelectionScreen(arg0, arg0 + 0x2528);
    ShowControlWithParams(arg0 + 0x5438, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x54ec) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void OpenSceneTextInputPrompt(void *arg0) {
    LoadTwoResources(&target_021e2064);
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) ((M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~2) | 5);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 4);
    LoadScreenTilemap(&target_021a0b20, &Thunk_DestructMusicArrangeScene_021e212c, 0, 0);
    LoadScreenTilemap(&target_021a0ad0, &target_021e2138, 0, 0);
    SetProfileControlsVisibility(arg0);
    SetControlVisibility(arg0 + 0x4CB8, 1);
    SetControlVisibility(arg0 + 0x5070, 1);
    SetSpriteAnimationIndex(arg0 + 0x5138, 0x21);
    DrawPromptText((s32 *) arg0, arg0 + 0x24D8, GetMessageString(&target_021a2760, 0x180012));
    SetControlVisibility(arg0 + 0xC84, 1);
    CloseControlIfOpen(arg0 + 0xC84);
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
    SeekControlAnimationToEnd(arg0 + 0xC84);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x180008));
    ActivateSceneTextEditor(arg0);
    OpenTextInputEditor(arg0 + 0x5514, arg0 + 0x10B60);
    M2C_FIELD(arg0, void (**)(s32), 0x10B5C) = PickRandomMessageFromBank54;
    ShowControlWithParams(arg0 + 0x5438, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x54ec) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

