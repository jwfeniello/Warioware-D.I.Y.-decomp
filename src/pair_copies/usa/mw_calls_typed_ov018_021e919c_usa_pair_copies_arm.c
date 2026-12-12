/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollScorePageLeft ov018_021e919c_usa_pair_copies
#define SetControlVisibility target_0200ea20
#define ClampInt_021de4e0 target_021de4e0
#define PasteSelectedNotes target_021e9dac
#define ShowTrackSelectionControls target_021ea1b8
#define DrawScoreGridTiles target_021ea40c
#define RefreshScoreNoteSprites target_021ea7ec
#define SetMusicCursorPosition target_021eaf00
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdatePlayheadSprites target_021eb160
#define PositionSoundPanelWidget target_021eb3a4
#define UpdateSoundPanelSelectionFlag target_021eb4fc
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

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov018_021e8754_arg0_field2b758 {
    u8 padding_0[22];
    u16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_func_ov018_021e8754_arg0 {
    u8 padding_0[9922];
    s16 field_26c2;
    u8 padding_26c4[9417];
    u8 field_4b8d;
    u8 padding_4b8e[158646];
    u32 field_2b744;
    u8 padding_2b748[4];
    u32 field_2b74c;
    u8 padding_2b750[4];
    u32 field_2b754;
    struct Data_func_ov018_021e8754_arg0_field2b758 * field_2b758;
    u8 padding_2b75c[8];
    u32 field_2b764;
    u8 padding_2b768[1936];
    s32 field_2bef8;
    u32 field_2befc;
    u32 field_2bf00;
    u32 field_2bf04;
    u32 field_2bf08;
    u8 padding_2bf0c[4];
    s32 field_2bf10;
    s32 field_2bf14;
};
struct Data_func_ov018_021e8754_arg1 {
    u8 padding_0[16];
    s16 field_10;
    u8 padding_12[12];
    u8 field_1e;
};
struct Data_func_ov018_021e919c_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[177840];
    u32 field_2b74c;
    u8 padding_2b750[4];
    s32 field_2b754;
    u32 field_2b758;
    u8 padding_2b75c[1984];
    u32 field_2bf1c;
    u32 field_2bf20;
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
struct Data_func_ov018_021ea1b8_arg0 {
    u8 padding_0[16344];
    u8 field_3fd8;
    u8 padding_3fd9[367];
    u8 field_4148;
    u8 padding_4149[367];
    u8 field_42b8;
    u8 padding_42b9[160937];
    u8 field_2b762;
    u8 padding_2b763[1973];
    u32 field_2bf18;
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
struct Data_func_ov018_021eaa44_arg0 {
    u8 padding_0[45000];
    s16 field_afc8;
};
struct Data_func_ov018_021eaf00_arg0 {
    u8 padding_0[43528];
    u16 field_aa08;
    u16 field_aa0a;
    u8 padding_aa0c[134464];
    u32 field_2b74c;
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
struct Data_func_ov018_021eb160_arg0 {
    u8 padding_0[24176];
    u16 field_5e70;
    u8 padding_5e72[1686];
    u16 field_6508;
    u8 padding_650a[17294];
    u16 field_a898;
    u8 padding_a89a[134834];
    u32 field_2b74c;
    u8 padding_2b750[1808];
    s32 field_2be60;
};
struct Data_func_ov018_021eb3a4_arg0 {
    u8 padding_0[15672];
    u32 field_3d38;
    u32 field_3d3c;
    u8 padding_3d40[162316];
    u32 field_2b74c;
};
struct Data_func_ov018_021eb4fc_arg0 {
    u8 padding_0[177988];
    u32 field_2b744;
    u8 padding_2b748[12];
    u32 field_2b754;
    u8 padding_2b758[17];
    u8 field_2b769;
};
extern M2C_UNK target_020bfc00;
s32 target_021eaa44(struct Data_func_ov018_021eaa44_arg0 *);
typedef struct { u32 first, second; } RecoveredPair;
u32 target_021e8754(struct Data_func_ov018_021e8754_arg0 *, struct Data_func_ov018_021e8754_arg1 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void ClampInt_021de4e0(s32 *, s32, s32);
void PasteSelectedNotes(struct Data_func_ov018_021e9dac_arg0 *);
void ShowTrackSelectionControls(struct Data_func_ov018_021ea1b8_arg0 *);
void DrawScoreGridTiles(struct Data_func_ov018_021ea40c_arg0 *);
void RefreshScoreNoteSprites(struct Data_func_ov018_021ea7ec_arg0 *);
void target_021eac94(void *);
void SetMusicCursorPosition(struct Data_func_ov018_021eaf00_arg0 *);
void UpdateNoteSelectionHighlight_021eaf3c(struct Data_func_ov018_021eaf3c_arg0 *);
void UpdatePlayheadSprites(struct Data_func_ov018_021eb160_arg0 *);
void PositionSoundPanelWidget(struct Data_func_ov018_021eb3a4_arg0 *);
void UpdateSoundPanelSelectionFlag(struct Data_func_ov018_021eb4fc_arg0 *);

void ScrollScorePageLeft(struct Data_func_ov018_021e919c_arg0 *arg0) {
    s32 var_r4;

    if (arg0->field_2bf1c != arg0->field_2bf20) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    if (var_r4 != 0) {
        ShowTrackSelectionControls((struct Data_func_ov018_021ea1b8_arg0 *) arg0);
    }
    arg0->field_2b74c -= 1;
    ClampInt_021de4e0((s32 *) (&arg0->padding_9c[0x2B0] + 0x2B400), 0, 0x10);
    DrawScoreGridTiles((struct Data_func_ov018_021ea40c_arg0 *) arg0);
    target_021e8754((struct Data_func_ov018_021e8754_arg0 *) arg0, (struct Data_func_ov018_021e8754_arg1 *) (&arg0->padding_0[0xC] + 0x21C00));
    if ((s32) arg0->field_2b754 >= (s32) (arg0->field_2b74c + 0x10)) {
        arg0->field_2b754 = -1;
        UpdateSoundPanelSelectionFlag((struct Data_func_ov018_021eb4fc_arg0 *) arg0);
        arg0->field_2b758 = 0;
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_9c[0x100] + 0x21C00), 0);
    }
    if (var_r4 != 0) {
        PasteSelectedNotes((struct Data_func_ov018_021e9dac_arg0 *) arg0);
    }
    RefreshScoreNoteSprites((struct Data_func_ov018_021ea7ec_arg0 *) arg0);
    target_021eaa44((struct Data_func_ov018_021eaa44_arg0 *) arg0);
    target_021eac94(arg0);
    SetMusicCursorPosition((struct Data_func_ov018_021eaf00_arg0 *) arg0);
    UpdateNoteSelectionHighlight_021eaf3c((struct Data_func_ov018_021eaf3c_arg0 *) arg0);
    if (arg0->field_2b74c == 0) {
        PositionSoundPanelWidget((struct Data_func_ov018_021eb3a4_arg0 *) arg0);
        *(RecoveredPair *)&arg0->field_94 = *(const RecoveredPair *)&target_020bfc00;
    }
    UpdatePlayheadSprites((struct Data_func_ov018_021eb160_arg0 *) arg0);
}

