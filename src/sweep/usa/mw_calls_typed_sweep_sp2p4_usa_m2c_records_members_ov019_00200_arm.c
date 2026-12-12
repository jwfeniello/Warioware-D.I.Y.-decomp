/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRegionPopupButtons ov019_021fc8a0_usa_m2c_records_members_sweep_sp2p4_natural
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_ov019_021fc8a0_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[174971];
    u8 field_2b82c;
    u8 padding_2b82d[3];
    s16 field_2b830;
    u8 padding_2b832[2];
    s16 field_2b834;
};
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);

void UpdateRegionPopupButtons(struct Data_func_ov019_021fc8a0_arg0 *arg0) {
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x298] + 0x3800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[8] + 0x3C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x178] + 0x3C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x2E8] + 0x3C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x3B8] + 0x3400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x128] + 0x3800), 0);
    if ((((u32) (arg0->field_cb0 << 0x1F) >> 0x1F) == 0) && ((s32) (arg0->field_2b830 + arg0->field_2b834) > 0x80)) {
        if (arg0->field_2b82c != 0) {
            SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x2E8] + 0x3C00), 1);
        } else {
            SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x298] + 0x3800), 1);
        }
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x128] + 0x3800), (s32) arg0->field_2b82c);
        return;
    }
    if (arg0->field_2b82c != 0) {
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x178] + 0x3C00), 1);
    } else {
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x298] + 0x3800), 1);
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x3B8] + 0x3400), (s32) arg0->field_2b82c);
}

