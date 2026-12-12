/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferEntryScrollAnimationForwardA ov005_021f8c70_usa_m2c
#define ProcessField22BD8 ov005_021f93dc_usa_m2c
#define CommitTransferSlotChanges ov005_021f8528_usa_m2c
#define UpdateTransferEntryScrollAnimationForwardB ov005_021f93f0_usa_m2c
#define IsTransferSendModeActive ov005_021fa288_usa_m2c
#define UpdateTransferEntryScrollAnimation target_021f8c80
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_Call02022258 target_020266d4
#define ResetTextEditorState target_0203b330
#define SaveTransferChanges target_021f8284
#define RefreshTransferSlotActions target_021f8304
#define DrawTransferEntryStatusText target_021f84b0
#define UpdateTransferContextByte target_021ffffc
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


 GetTransferContext_020263b8();
 Transfer_Call02022258();
 ResetTextEditorState();
 SaveTransferChanges();
 RefreshTransferSlotActions();
 DrawTransferEntryStatusText();
 UpdateTransferEntryScrollAnimation();
 target_021fee74();
 UpdateTransferContextByte();
extern s32 target_021a2b84;
extern s32 target_021a2bc8;
extern s8 target_021a2b5f;

void UpdateTransferEntryScrollAnimationForwardA(void *arg0) {
    UpdateTransferEntryScrollAnimation(arg0, 1);
}

void ProcessField22BD8(void *arg0) {
    ResetTextEditorState(M2C_FIELD(arg0, s32 *, 0x22BD8));
}

void CommitTransferSlotChanges(void *arg0) {
    Transfer_Call02022258(GetTransferContext_020263b8(), target_021a2b84 + (target_021a2bc8 * 5));
    UpdateTransferContextByte(arg0);
    target_021a2b5f = 1;
    SaveTransferChanges(arg0);
    target_021fee74(arg0, 1);
    RefreshTransferSlotActions(arg0);
    DrawTransferEntryStatusText(arg0);
}

void UpdateTransferEntryScrollAnimationForwardB(void *arg0) {
    UpdateTransferEntryScrollAnimation(arg0, 1);
}

s32 IsTransferSendModeActive(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x25F4) != 0) && (M2C_FIELD(arg0, s32 *, 0x25E4) == 2) && (M2C_FIELD(arg0, s32 *, 0x25EC) == 0)) {
        return 1;
    }
    return 0;
}

