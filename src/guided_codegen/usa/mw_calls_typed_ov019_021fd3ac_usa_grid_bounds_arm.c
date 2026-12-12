/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SnapEditorRegionToGrid ov019_021fd3ac_usa_grid_bounds
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

struct Data_func_ov019_021fd3ac_arg0 {
    u8 padding_0[178222];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
};

void SnapEditorRegionToGrid(struct Data_func_ov019_021fd3ac_arg0 *arg0) {
    s16 temp_r1;
    s16 temp_r2;
    s16 temp_r1_2;
    s16 temp_r2_2;
    s16 temp_r2_3;
    s16 temp_r2_4;
    s16 temp_r3;
    s16 temp_r3_2;

    temp_r3 = arg0->field_2b832;
    temp_r2 = arg0->field_2b82e;
    if ((s32) temp_r2 < (s32) temp_r3) {
        arg0->field_2b82e = (temp_r2 + 4) & ~7;
        arg0->field_2b832 = (arg0->field_2b832 + 5) & ~7;
        if (arg0->field_2b82e != arg0->field_2b832) {
            arg0->field_2b832--;
        }
    } else if ((s32) temp_r2 > (s32) temp_r3) {
        arg0->field_2b82e = (temp_r2 + 5) & ~7;
        arg0->field_2b832 = (arg0->field_2b832 + 4) & ~7;
        temp_r3_2 = arg0->field_2b82e;
        if (temp_r3_2 != arg0->field_2b832) {
            arg0->field_2b82e = temp_r3_2 - 1;
        }
    } else {
        arg0->field_2b82e = (temp_r2 + 4) & ~7;
        arg0->field_2b832 = (arg0->field_2b832 + 4) & ~7;
    }
    temp_r2_3 = arg0->field_2b834;
    temp_r1 = arg0->field_2b830;
    if ((s32) temp_r1 < (s32) temp_r2_3) {
        arg0->field_2b830 = (temp_r1 + 4) & ~7;
        arg0->field_2b834 = (arg0->field_2b834 + 5) & ~7;
        if (arg0->field_2b830 != arg0->field_2b834) {
            arg0->field_2b834--;
        }
        return;
    }
    if ((s32) temp_r1 > (s32) temp_r2_3) {
        arg0->field_2b830 = (temp_r1 + 5) & ~7;
        arg0->field_2b834 = (arg0->field_2b834 + 4) & ~7;
        temp_r2_4 = arg0->field_2b830;
        if (temp_r2_4 != arg0->field_2b834) {
            arg0->field_2b830 = temp_r2_4 - 1;
        }
        return;
    }
    arg0->field_2b830 = (temp_r1 + 4) & ~7;
    arg0->field_2b834 = (arg0->field_2b834 + 4) & ~7;
}
