/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferSlotActionButtonHandler ov005_021ee734_usa_reverse_pairs
#define PlaySoundEffect target_02005ba4
#define UpdateTransferSlotActions target_021ed7dc
#define SetTransferSelectionPreview target_02201e48
#define UpdateTransferNumberWidgets target_02202f1c
#define SetTransferPromptCallback target_021fc004_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
void PlaySoundEffect(void *, s32);
void UpdateTransferSlotActions(void *);
void target_021eda80(void *, s32, s32);
void SetTransferSelectionPreview(void *, s32, s32, u32);
void UpdateTransferNumberWidgets(void *, s32);

void TransferSlotActionButtonHandler(void *arg0) {
    extern void SetTransferPromptCallback(void *, s32, Copy2);
    Copy2 local_0_2;

    target_021eda80(arg0, 1, 0);
    UpdateTransferSlotActions(arg0);
    PlaySoundEffect(arg0 + 0x4BB88, 0x24);
    SetTransferSelectionPreview(arg0, 0, 0, 0U);
    UpdateTransferNumberWidgets(arg0, 0);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x250);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
}
