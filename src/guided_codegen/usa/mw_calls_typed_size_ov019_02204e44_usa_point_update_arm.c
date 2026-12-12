/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartEditorHeaderMotionShort ov019_02204e44_usa_point_update
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_StartWidgetMotionDefault_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[8];
    u32 field_20;
    u32 field_24;
    u32 field_28;
};
struct Data_UpdateAnimationTimer_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[8];
    u16 field_10;
    u8 padding_12[6];
    u16 field_18;
    u8 padding_1a[2];
    u8 field_1c;
    u8 padding_1d[7];
    u32 field_24;
};
struct Data_func_ov019_02204e44_arg0 {
    u8 padding_0[60452];
    u32 field_ec24;
    u32 field_ec28;
    u8 padding_ec2c[8];
    u16 field_ec34;
    u8 padding_ec36[2];
    u16 field_ec38;
    u16 field_ec3a;
    u16 field_ec3c;
    u8 padding_ec3e[2];
    u8 field_ec40;
    u8 padding_ec41[7];
    u32 field_ec48;
    u8 padding_ec4c[104];
    u32 field_ecb4;
    u32 field_ecb8;
    u8 padding_ecbc[117656];
    u8 field_2b854;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_0220b5e0;
void StartWidgetMotionDefault(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);

void StartEditorHeaderMotionShort(struct Data_func_ov019_02204e44_arg0 *arg0) {
    M2C_UNK outgoing_c;
    M2C_UNK outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;
    u32 temp_r1;
    u8 var_r1;

    UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *) (&arg0->padding_0[0x24] + 0xEC00));
    outgoing_0 = 0x38;
    outgoing_4 = 0;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x24] + 0xEC00), 0U, -1, -0xC, outgoing_0, outgoing_4);
    outgoing_0 = 0x38;
    outgoing_4 = 2;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x24] + 0xEC00), 0xCU, -1, -0xC, outgoing_0, outgoing_4);
    outgoing_0 = 0x38;
    outgoing_4 = 2;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x24] + 0xEC00), 0x14U, -1, -0xC, outgoing_0, outgoing_4);
    outgoing_0 = 0x38;
    outgoing_4 = 0;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x24] + 0xEC00), 0x1CU, -1, 0, outgoing_0, outgoing_4);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_0220b5e0, u32 *, 0xC0);
        point.y = VOL_FIELD(&target_0220b5e0, s32 *, 0xC4) - 0x70;
        *(struct Point *)&(arg0->field_ecb4) = point;
    }
    if (arg0->field_2b854 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_2b854 = var_r1;
}
