/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimatedButtonPress ov006_021e0894_usa_point_update
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define NULL 0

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
struct Data_func_ov006_021e0894_arg1 {
    u32 field_0;
    u8 padding_4[28];
    u8 field_20;
};
struct Data_func_ov006_021e0894_arg0 {
    u8 padding_0[17252];
    u32 field_4364;
    u32 field_4368;
    u8 padding_436c[8];
    u16 field_4374;
    u8 padding_4376[2];
    u16 field_4378;
    u16 field_437a;
    u16 field_437c;
    u8 padding_437e[2];
    u8 field_4380;
    u8 padding_4381[7];
    u32 field_4388;
    u8 padding_438c[104];
    u32 field_43f4;
    u32 field_43f8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021e17a0;
void StartWidgetMotionDefault(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void ActivateButtonAndPlaySound(void *, u32 *, u8, s32, s32);

void UpdateAnimatedButtonPress(struct Data_func_ov006_021e0894_arg0 *arg0, struct Data_func_ov006_021e0894_arg1 *arg1) {
    M2C_UNK outgoing_c;
    M2C_UNK outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;
    u32 temp_r1;
    u8 *temp_r5;

    arg1->field_20 |= 0x80;
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, &arg1->field_0, 0U, 1, outgoing_0);
    temp_r5 = &arg0->padding_0[0x364] + 0x4000;
    if (temp_r5 != NULL) {
        UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *) temp_r5);
        outgoing_0 = 0;
        outgoing_4 = 2;
        StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) temp_r5, 0U, -1, 0, outgoing_0, outgoing_4);
        outgoing_0 = -0x1C;
        outgoing_4 = 1;
        StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) temp_r5, 8U, -1, 0, outgoing_0, outgoing_4);
    }
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e17a0, u32 *, 0x40);
        point.y = VOL_FIELD(&target_021e17a0, s32 *, 0x44) - 0x70;
        *(struct Point *)&(arg0->field_43f4) = point;
    }
}
