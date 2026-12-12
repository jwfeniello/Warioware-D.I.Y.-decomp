/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSaveRecordWidget main_0203e9f4_usa_field_access
#define StartWidgetMotionDefault target_0200d75c
#define gNoCallback target_020bfc00
#define GetSaveRecordTableEntry target_0202a41c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SaveWidgetPositionAndReset target_0200ee98
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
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
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SaveWidgetPositionAndReset_arg0 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[12];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    s16 field_38;
    s16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
};
struct Data_ShowSaveRecordWidget_arg0 {
    u8 padding_0[38216];
    s16 field_9548;
    s16 field_954a;
    u8 padding_954c[12];
    u32 field_9558;
    u32 field_955c;
    u8 field_9560;
    u8 padding_9561[7];
    u16 field_9568;
    u8 padding_956a[2];
    s16 field_956c;
    s16 field_956e;
    u16 field_9570;
    u8 padding_9572[2];
    u8 field_9574;
    u8 padding_9575[7];
    u32 field_957c;
    u8 padding_9580[104];
    u32 field_95e8;
    u32 field_95ec;
    u8 padding_95f0[212];
    u8 field_96c4;
    u8 field_96c5;
    u8 padding_96c6[702];
    u32 field_9984;
    u8 padding_9988[22];
    u8 field_999e;
    u8 padding_999f[65];
    u32 field_99e0;
};
extern M2C_UNK gNoCallback;
u16 GetSaveRecordTableEntry(M2C_UNK *, s32, s32);
void StartWidgetMotionDefault(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SaveWidgetPositionAndReset(struct Data_SaveWidgetPositionAndReset_arg0 *);

struct WordPair {u32 first,second;};

void ShowSaveRecordWidget(struct Data_ShowSaveRecordWidget_arg0 *arg0) {
    s32 outgoing_4;
    s32 outgoing_0;
    s32 var_r1;

    SaveWidgetPositionAndReset((struct Data_SaveWidgetPositionAndReset_arg0 *) (&arg0->padding_0[0x134] + 0x9400));
    UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *) (&arg0->padding_0[0x158] + 0x9400));
    outgoing_0 = 0;
    outgoing_4 = 1;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x158] + 0x9400), 0U, -1, 0, outgoing_0, outgoing_4);
    outgoing_0 = 0;
    outgoing_4 = 1;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x158] + 0x9400), 0x10U, -1, -2, outgoing_0, outgoing_4);
    outgoing_0 = 0;
    outgoing_4 = 1;
    StartWidgetMotionDefault((struct Data_StartWidgetMotionDefault_arg0 *) (&arg0->padding_0[0x158] + 0x9400), 0x20U, -1, 0, outgoing_0, outgoing_4);
    arg0->field_9560 |= 2;
    {*(struct WordPair *)&arg0->field_95e8 = *(const struct WordPair *)&gNoCallback;}
    if ((arg0->field_999e != 0) && (GetSaveRecordTableEntry((s32 *) arg0->field_99e0, (s32) arg0->field_9984, 0x5A) != 0)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x2A4] + 0x9400), var_r1);
}
