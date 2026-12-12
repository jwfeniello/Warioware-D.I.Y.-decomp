/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRankedMenuRecord ov002_021e8d14_usa_call_args
#define gFont target_021a0a38
#define GetRankedMenuRecord target_021eb42c
#define QueueCanvasToVram target_01ff87cc
#define NNS_G2dTextCanvasInit target_0203734c
#define NNS_G2dCharCanvasInitForBG target_0208b098
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_CopyTilesWithDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_SetRect_0203734c_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
};
struct Data_DrawTextDefaultFont_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u32 field_14;
};
struct Data_func_ov002_021e8d14_arg0 {
    u8 padding_0[9868];
    u32 field_268c;
    u32 field_2690;
};
struct Data_func_ov002_021e8dd8_arg2 {
    u8 padding_0[1];
    s8 field_1;
    u16 field_2;
};
struct Data_func_ov002_021e8dd8_arg1_field4_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov002_021e8dd8_arg1 {
    u8 padding_0[4];
    struct Data_func_ov002_021e8dd8_arg1_field4_field0 ** field_4;
};
struct Data_func_ov002_021eb42c_result {
    s8 field_0;
    s8 field_1;
    u16 field_2;
};

extern s32 gFont;
extern s32 target_021a2c7c;
extern s32 target_021a2cc0;
struct Data_func_ov002_021eb42c_result * GetRankedMenuRecord(void *, s32, s32, s32);
void QueueCanvasToVram(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
void NNS_G2dTextCanvasInit(struct Data_SetRect_0203734c_arg0 *, M2C_UNK *, M2C_UNK *, s32, s32);
void NNS_G2dCharCanvasInitForBG(struct Data_DrawTextDefaultFont_arg0 *, s32, s32, s32, s32);
void target_021e8dd8(void *, struct Data_func_ov002_021e8dd8_arg1 *, struct Data_func_ov002_021e8dd8_arg2 *, int);

void DrawRankedMenuRecord(struct Data_func_ov002_021e8d14_arg0 *arg0) {
    s32 outgoing_0;
    struct Data_DrawTextDefaultFont_arg0 sp14;
    struct Data_SetRect_0203734c_arg0 sp4;
    s32 var_r8;

    outgoing_0 = 4;
    NNS_G2dCharCanvasInitForBG(&sp14, (s32) arg0->field_268c, 0x17, 0x11, outgoing_0);
    outgoing_0 = 0;
    NNS_G2dTextCanvasInit(&sp4, (s32 *) &sp14, &gFont, 0, outgoing_0);
    M2C_FIELD(sp14.field_14, M2C_UNK (**)(struct Data_DrawTextDefaultFont_arg0 *, M2C_UNK), 4)(&sp14, 0);
    var_r8 = 0;
    do {
        target_021e8dd8(arg0, (struct Data_func_ov002_021e8dd8_arg1 *) &sp4, (struct Data_func_ov002_021e8dd8_arg2 *) GetRankedMenuRecord(arg0, target_021a2c7c, target_021a2cc0, var_r8), var_r8);
        var_r8 += 1;
    } while (var_r8 < 0xA);
    QueueCanvasToVram((struct Data_CopyTilesWithDefault_arg0 *) (&arg0->padding_0[0x288] + 0x2400), 0x17, 0x20);
}
