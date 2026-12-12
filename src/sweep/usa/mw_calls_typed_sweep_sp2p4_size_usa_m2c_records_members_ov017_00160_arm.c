/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveCanvasUndoSnapshot ov017_021f1a80_usa_m2c_records_members_sweep_sp2p4_natural_s
#define CopyCanvasLayerBuffer target_02012c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_CopyCanvasLayerBuffer_arg0 {
    u8 padding_0[8];
    u32 field_8;
    u8 padding_c[8];
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 padding_2c[56];
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
};
struct Data_CopyCanvasLayerBuffer_arg1 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
};
struct Data_func_ov017_021f1a80_arg0 {
    u8 padding_0[118178];
    u8 field_1cda2;
    u8 padding_1cda3[3997];
    u32 field_1dd40;
};
M2C_UNK * CopyCanvasLayerBuffer(struct Data_CopyCanvasLayerBuffer_arg0 *, struct Data_CopyCanvasLayerBuffer_arg1 *);

void SaveCanvasUndoSnapshot(struct Data_func_ov017_021f1a80_arg0 *arg0) {
    s32 var_r0;
    s32 var_r9;
    u32 temp_r1;
    u32 var_r1;
    void *temp_r2;

    if (arg0->field_1cda2 != 0) {
        return;
    }
    arg0->field_1cda2 = 1;
    var_r9 = 0;
    do {
        temp_r1 = arg0->field_1dd40;
        temp_r2 = &arg0->padding_0[0xE40] + 0x1C000 + (var_r9 << 8);
        if (temp_r1 == 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        CopyCanvasLayerBuffer(temp_r2 + (var_r0 << 7), temp_r2 + (temp_r1 << 7));
        var_r9 += 1;
    } while (var_r9 < 4);
    if (arg0->field_1dd40 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_1dd40 = var_r1;
}

