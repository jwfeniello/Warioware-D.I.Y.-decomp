/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSoundEditorPasteAction_021e4e90 ov018_021e4e90_usa_refined
#define GetEntryAt target_0201168c
#define PlaySoundEffect target_02005ba4
#define SetPromptTextFromTable target_02037cb4
#define ResetEditorIdleTimer target_02039d3c
#define PasteSelectedNotes target_021e9dac
#define DrawScoreGridTiles target_021ea40c
#define RefreshScoreNoteSprites target_021ea7ec
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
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

struct Data_GetEntryAt_arg0 {
    u8 padding_0[204];
    u32 field_cc;
};
struct Data_SetPromptTextFromTable_arg0 {
    u8 padding_0[9168];
    u32 field_23d0;
};
struct Data_SetPromptTextFromTable_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_SetPromptTextFromTable_arg1 {
    u8 padding_0[4];
    struct Data_SetPromptTextFromTable_arg1_field4 * field_4;
};
struct Data_ResetEditorIdleTimer_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
};
struct Data_func_ov018_021e4e90_arg0 {
    u8 padding_0[11642];
    s16 field_2d7a;
    u8 padding_2d7c[3964];
    u8 field_3cf8;
    u8 padding_3cf9[735];
    u8 field_3fd8;
    u8 padding_3fd9[367];
    u8 field_4148;
    u8 padding_4149[161275];
    u32 field_2b744;
};
struct Data_func_ov018_021e9dac_arg0 {
    u8 padding_0[177988];
    u32 field_2b744;
    u8 padding_2b748[4];
    u32 field_2b74c;
    u8 padding_2b750[1968];
    u32 field_2bf00;
    u32 field_2bf04;
    u32 field_2bf08;
    u8 padding_2bf0c[4];
    u32 field_2bf10;
    u32 field_2bf14;
};
struct Data_func_ov018_021ea40c_arg0 {
    u8 padding_0[9922];
    s16 field_26c2;
    u8 padding_26c4[168072];
    u32 field_2b74c;
    u8 padding_2b750[4];
    u32 field_2b754;
};
struct Data_func_ov018_021ea7ec_arg0 {
    u8 padding_0[45000];
    s16 field_afc8;
    u16 field_afca;
    u8 padding_afcc[50476];
    u16 field_174f8;
    u16 field_174fa;
    u8 padding_174fc[82512];
    s32 field_2b74c;
};
struct Data_func_ov018_021eaf3c_arg0 {
    u8 padding_0[43896];
    u16 field_ab78;
    u16 field_ab7a;
    u8 padding_ab7c[134096];
    u32 field_2b74c;
    u8 padding_2b750[1968];
    u32 field_2bf00;
    u8 padding_2bf04[4];
    u32 field_2bf08;
    u8 padding_2bf0c[4];
    u32 field_2bf10;
    u8 padding_2bf14[4];
    u32 field_2bf18;
};
extern M2C_UNK target_020c94f4;
void * GetEntryAt(struct Data_GetEntryAt_arg0 *, u32);
void PlaySoundEffect(void *, s32);
void SetPromptTextFromTable(struct Data_SetPromptTextFromTable_arg0 *, struct Data_SetPromptTextFromTable_arg1 *, s32);
void ResetEditorIdleTimer(struct Data_ResetEditorIdleTimer_arg0 *);
void PasteSelectedNotes(struct Data_func_ov018_021e9dac_arg0 *);
void DrawScoreGridTiles(struct Data_func_ov018_021ea40c_arg0 *);
void RefreshScoreNoteSprites(struct Data_func_ov018_021ea7ec_arg0 *);
void target_021eac94(void *);
void UpdateNoteSelectionHighlight_021eaf3c(struct Data_func_ov018_021eaf3c_arg0 *);

void HandleSoundEditorPasteAction_021e4e90(struct Data_func_ov018_021e4e90_arg0 *arg0) {
    s32 var_r1;
    s32 var_r2;
    u32 temp_r0;

    SetPromptTextFromTable((struct Data_SetPromptTextFromTable_arg0 *) arg0, GetEntryAt((struct Data_GetEntryAt_arg0 *) (&arg0->padding_0[0xA4] + 0x2C00), (u32) arg0->field_2d7a), 0);
    PlaySoundEffect(&arg0->padding_0[0x7C] + 0x23400, 5);
    PasteSelectedNotes((struct Data_func_ov018_021e9dac_arg0 *) arg0);
    RefreshScoreNoteSprites((struct Data_func_ov018_021ea7ec_arg0 *) arg0);
    target_021eac94(arg0);
    UpdateNoteSelectionHighlight_021eaf3c((struct Data_func_ov018_021eaf3c_arg0 *) arg0);
    DrawScoreGridTiles((struct Data_func_ov018_021ea40c_arg0 *) arg0);
    var_r1 = 0;
    var_r2 = 0;
    temp_r0 = arg0->field_2b744;
    if ((temp_r0 != 0) && (temp_r0 != 4)) {
        var_r2 = 1;
    }
    if ((var_r2 != 0) && (((u32) (arg0->field_4148 << 0x1F) >> 0x1F) == 0)) {
        var_r1 = 1;
    }
    arg0->field_3fd8 = (arg0->field_3fd8 & ~1) | (var_r1 & 1);
    arg0->field_3cf8 = (arg0->field_3cf8 & ~1) | 1;
    if ((s32) M2C_FIELD(&target_020c94f4, s32 *, 0x254) < 0) {
        M2C_FIELD(&target_020c94f4, s32 *, 0x254) = (s32) (0 - M2C_FIELD(&target_020c94f4, s32 *, 0x254));
    }
    ResetEditorIdleTimer((struct Data_ResetEditorIdleTimer_arg0 *) arg0);
}

