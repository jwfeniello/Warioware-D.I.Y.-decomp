/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessSceneDataTable ov011_021e1fd0_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov011_021e1fd0_arg0 {
    u8 padding_0[84844];
    u32 field_14b6c;
    u32 field_14b70;
    u32 field_14b74;
    u32 field_14b78;
};

void ProcessSceneDataTable(struct Data_func_ov011_021e1fd0_arg0 *arg0, s32 arg1) {
    s32 temp_r2;

    arg0->field_14b6c += arg0->field_14b74;
    temp_r2 = (arg1 * 0x54) + (s32) (&arg0->padding_0[0x16C] + 0x14800);
    if (((s32) arg0->field_14b74 < 0) && ((s32) arg0->field_14b6c < 0x80000)) {
        arg0->field_14b6c = 0x80000;
        arg0->field_14b74 = 0;
    }
    if (((s32) arg0->field_14b74 > 0) && ((s32) arg0->field_14b6c > 0x80000)) {
        arg0->field_14b6c = 0x80000;
        arg0->field_14b74 = 0;
    }
    arg0->field_14b70 += arg0->field_14b78;
    if (((s32) arg0->field_14b78 < 0) && ((s32) arg0->field_14b70 < 0x68000)) {
        arg0->field_14b70 = 0x68000;
        arg0->field_14b78 = 0;
    }
    if (((s32) arg0->field_14b78 > 0) && ((s32) arg0->field_14b70 > 0x68000)) {
        arg0->field_14b70 = 0x68000;
        arg0->field_14b78 = 0;
    }
    M2C_FIELD(temp_r2, s32 *, 8) = (s32) ((s32) arg0->field_14b6c >> 0xC);
    M2C_FIELD(temp_r2, s32 *, 0xC) = (s32) ((s32) arg0->field_14b70 >> 0xC);
    M2C_FIELD(temp_r2, s32 *, 0x24) = (s32) M2C_FIELD(temp_r2, s32 *, 8);
    M2C_FIELD(temp_r2, s32 *, 0x28) = (s32) M2C_FIELD(temp_r2, s32 *, 0xC);
}

