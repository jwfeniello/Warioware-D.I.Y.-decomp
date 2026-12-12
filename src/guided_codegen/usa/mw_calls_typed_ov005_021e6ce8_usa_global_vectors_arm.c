/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptIfEnabled ov005_021e6ce8_usa_global_vectors
#define SetTransferPanelCallback target_021fbcd8_a2485581291
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov005_021e6ce8_arg0 {
    u8 padding_0[9640];
    u8 field_25a8;
    u8 field_25a9;
};
struct Data_func_ov005_021fbcd8_arg0 {
    u8 padding_0[9540];
    u32 field_2544;
    u32 field_2548;
    u8 field_254c;
};
extern M2C_UNK target_02205f70;

typedef struct { s32 x, y; } CoordinatePair;

void StartTransferPromptIfEnabled(struct Data_func_ov005_021e6ce8_arg0 *arg0) {
    extern void SetTransferPanelCallback();
    if (arg0->field_25a8 == 0) {
        return;
    }
    arg0->field_25a9 = 1;
    struct Data_func_ov005_021fbcd8_arg0 * call_value_6_0 = (struct Data_func_ov005_021fbcd8_arg0 *)((struct Data_func_ov005_021fbcd8_arg0 *) arg0);
    SetTransferPanelCallback(call_value_6_0, M2C_FIELD(&target_02205f70, const CoordinatePair *, 0), 1);
    arg0->field_25a8 = 1;
}
