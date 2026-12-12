/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTransferScreen ov005_021e1004_usa_indexed_structs
#define SetTransferPanelCallback target_021fbcd8_a2485581291
#define LoadTransferScreenAssets target_021ef884
#define LoadTransferRecordData target_02202a90
#define InitScene_021e1134 target_021e1134
#define OpenTransferSelectionPanel target_021ea204
#define StartTransferPromptAnimation target_02202800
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

struct Data_func_ov005_021e1004_arg0 {
    u8 padding_0[9552];
    u8 field_2550;
};
struct Data_func_ov005_021e1134_arg0 {
    u8 padding_0[9564];
    u32 field_255c;
};
struct Data_func_ov005_021ea204_arg0 {
    u8 padding_0[9700];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
};
struct Data_func_ov005_021fbcd8_arg0 {
    u8 padding_0[9540];
    u32 field_2544;
    u32 field_2548;
    u8 field_254c;
};
struct Data_func_ov005_02202800_arg0 {
    u8 padding_0[9804];
    u8 field_264c;
};
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_022057b8;
extern M2C_UNK target_02206238;
extern s32 target_020c0b78;
void InitScene_021e1134(struct Data_func_ov005_021e1134_arg0 *);
void OpenTransferSelectionPanel(struct Data_func_ov005_021ea204_arg0 *);
void LoadTransferScreenAssets(void *, s32, s32);
void target_021fbcd8(struct Data_func_ov005_021fbcd8_arg0 *, s8, s32, s32);
void StartTransferPromptAnimation();
void LoadTransferRecordData(void *, s32, s32);


typedef struct { s32 x,y; } Coord;

void InitTransferScreen(struct Data_func_ov005_021e1004_arg0 *arg0) {
    extern void SetTransferPanelCallback();
    extern void SetTransferPanelCallback();
    s32 var_r6;

    arg0->field_2550 = 1;
    InitScene_021e1134((struct Data_func_ov005_021e1134_arg0 *) arg0);
    StartTransferPromptAnimation((struct Data_func_ov005_02202800_arg0 *) arg0, *(const Coord *)&target_020bfc00);
    switch (target_020c0b78) {
    case 0:
        M2C_FIELD(arg0, s32 *, 0x25E4) = 2;
        var_r6 = 0;
        M2C_FIELD(arg0, s32 *, 0x25EC) = 0;
        M2C_FIELD(arg0, s8 *, 0x25F4) = 1;
        do {
            LoadTransferRecordData(arg0, var_r6, 1);
            var_r6 += 1;
        } while (var_r6 < 3);
        SetTransferPanelCallback((struct Data_func_ov005_021fbcd8_arg0 *) arg0, *(const Coord *)&target_022057b8, 1);
        break;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x25E4) = 2;
        M2C_FIELD(arg0, s32 *, 0x25EC) = 1;
        M2C_FIELD(arg0, s32 *, 0x25F0) = 0;
        s32 call_value_26_2 = (s32)(1);
        LoadTransferRecordData(arg0, 0, 1);
        LoadTransferScreenAssets(arg0, 1, 1);
        LoadTransferScreenAssets(arg0, 0, call_value_26_2);
        SetTransferPanelCallback((struct Data_func_ov005_021fbcd8_arg0 *) arg0, *(const Coord *)&target_02206238, 1);
        break;
    case 2:
        OpenTransferSelectionPanel((struct Data_func_ov005_021ea204_arg0 *) arg0);
        break;
    }
    target_020c0b78 = 3;
    arg0->field_2550 = 0;
}
