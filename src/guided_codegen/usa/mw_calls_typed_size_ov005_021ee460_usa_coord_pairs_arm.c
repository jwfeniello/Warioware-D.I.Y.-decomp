/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferEntryNamePrompt ov005_021ee460_usa_coord_pairs
#define PlaySoundEffect target_02005ba4
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define ConfigurePromptWindow_020386ec target_020386ec
#define StartAlternateTransferPromptAction target_021fc350
#define ShowTransferMenuPrompt target_021fcb2c
#define GetMessageString target_0200c3cc
#define GetCurrentTransferEntryName target_021ee154
#define SelectTransferDialogSprites target_021fc8ec
#define SetSpriteAnimationIndex target_0200aa2c
#define ConfigurePromptActions_02038290 target_02038290
#define MemCopyAsm target_020956d8
#define ConfigureTransferSelectionBindings target_021f9d50
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define SetTransferSelectionPreview target_02201e48
#define UpdateTransferEntrySprites target_022026c4
#define ConfigureTransferTransition target_0220276c
#define StartTransferPromptAnimation target_02202800
#define GetTransferRecordPayloadBuffer target_02202954
#define HideTransferPanel target_02202e40
#define UpdateTransferNumberWidgets target_02202f1c
#define StartTransferPayloadLoad target_022034c8
#define StartTransferPayloadLoadAlt target_02203508
#define UpdateTransferSlotActions target_021ed7dc
#define BeginTransferPromptTransition target_021ee264
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define ReplaceTransferPromptCallback target_021fc664
#define ValidateTransferArchive target_022013c0
#define GetTransferMessageBuffer target_02202524
#define GetTransferBuffer_02202904 target_02202904
#define FindTransferRecordSlot target_02202ae0
#define GetArrayElement16 target_02088374
#define GetTransferRecordInPair target_021ed528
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
M2C_UNK PlaySoundEffect();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK ExpandTextMarkers();
M2C_UNK SetMessageArg();
M2C_UNK ConfigurePromptActions_02038290();
M2C_UNK ConfigurePromptWindow_020386ec();
M2C_UNK MemCopyAsm();
M2C_UNK ConfigureTransferSelectionBindings();
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferPromptCallback();
M2C_UNK StartAlternateTransferPromptAction();
M2C_UNK SetTransferDialogText();
M2C_UNK ShowTransferMenuPrompt();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK DisableAllTransferSlots();
M2C_UNK SetTransferSelectionPreview();
M2C_UNK UpdateTransferEntrySprites();
M2C_UNK ConfigureTransferTransition();
M2C_UNK StartTransferPromptAnimation();
M2C_UNK GetTransferRecordPayloadBuffer();
M2C_UNK HideTransferPanel();
M2C_UNK UpdateTransferNumberWidgets();
M2C_UNK StartTransferPayloadLoad();
M2C_UNK StartTransferPayloadLoadAlt();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205200;
extern M2C_UNK target_02205340;
extern M2C_UNK target_022057d0;
extern M2C_UNK target_02205908;
extern M2C_UNK target_02205950;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_022063d0;
extern s32 target_021a2b80;
extern s32 target_021a2b84;
extern s32 target_021a2bb8;
extern s32 target_021a2bc8;
extern s32 target_021a2bd0;
extern s32 target_021a2bd8;
extern s32 UpdateTransferSlotActions();
extern s32 target_021eda80();
extern s32 BeginTransferPromptTransition();
extern s8 *target_021a2b90;
s32 GetMessageString();
s32 GetCurrentTransferEntryName();
s32 MarkTransferPromptRequestAndCheckIdle();
s32 ReplaceTransferPromptCallback();
s32 ValidateTransferArchive();
s32 GetTransferMessageBuffer();
s32 GetTransferBuffer_02202904();
s32 FindTransferRecordSlot();
u16 * GetArrayElement16();
void * GetTransferRecordInPair();
void * SelectTransferDialogSprites();

void ShowTransferEntryNamePrompt(void *arg0) {
    Copy2 local_0_2;


    void *temp_r5;

    StartAlternateTransferPromptAction(arg0, M2C_FIELD(&target_02205908, const Copy2 *, 0x0));
    SetMessageArg(arg0 + 0x28CC8, 0xB, GetCurrentTransferEntryName(arg0));
    temp_r5 = SelectTransferDialogSprites(arg0, 1);
    ExpandTextMarkers(arg0 + 0x28CC8, GetMessageString(&target_021a2760, 0x7003D));
    ShowTransferMenuPrompt(arg0, M2C_FIELD(arg0, s32 *, 0x28CCC), temp_r5, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x960);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    ConfigurePromptWindow_020386ec(arg0, temp_r5, local_0_2);
    PlaySoundEffect(arg0 + 0x4BB80, 0x26);
}
