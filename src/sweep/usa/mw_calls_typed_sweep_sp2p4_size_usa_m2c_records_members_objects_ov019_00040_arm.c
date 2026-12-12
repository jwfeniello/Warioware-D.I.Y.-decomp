/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorSubpanelCloseButton ov019_021e7da8_usa_m2c_records_members_objects_sweep_sp2p4_args_s
#define ActivateButtonAndPlaySound target_02037bd4
#define StopSoundHandle_02005be0 target_02005be0
#define ResetEditorIdleTimer target_02039d3c
#define InvalidateEditorListItems target_021fc764
#define AnimateEditorSlotControlMove target_021fd270
#define SetupScrolledPanelSlideB target_0220323c
#define PositionEditorPanel_0220421c target_0220421c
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

struct Data_StopSoundHandle_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_ResetEditorIdleTimer_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
};
struct Data_func_ov019_021e7da8_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[16427];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[735];
    u8 field_44d4;
    u8 padding_44d5[43271];
    u8 field_eddc;
    u8 padding_eddd[367];
    u8 field_ef4c;
    u8 padding_ef4d[116707];
    u32 field_2b730;
    u8 padding_2b734[180];
    u32 field_2b7e8;
    u32 field_2b7ec;
};
struct Data_func_ov019_021fc764_arg0 {
    u8 padding_0[72876];
    u8 field_11cac;
    u8 padding_11cad[2791];
    u8 field_12794;
    u8 padding_12795[102595];
    u32 field_2b858;
    u32 field_2b85c;
};
struct Data_func_ov019_0220323c_arg0 {
    u8 padding_0[178268];
    u32 field_2b85c;
};
struct Data_func_ov019_0220323c_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_0220421c_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
void StopSoundHandle_02005be0();
void ActivateButtonAndPlaySound();
void ResetEditorIdleTimer();
void InvalidateEditorListItems();
void AnimateEditorSlotControlMove();
void SetupScrolledPanelSlideB();
void PositionEditorPanel_0220421c();

void HandleEditorSubpanelCloseButton(struct Data_func_ov019_021e7da8_arg0 *arg0, s32 arg1) {
    s32 outgoing_0;
    u32 temp_r0;
    u32 temp_r2;

    temp_r2 = arg0->field_2b730;
    switch (temp_r2) {
    case 0x1C:
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
        break;
    case 0x3F:
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 4, outgoing_0);
        break;
    case 0x44:
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 7, outgoing_0);
        break;
    }
    arg0->field_58 |= 0x80;
    SetupScrolledPanelSlideB((struct Data_func_ov019_0220323c_arg0 *) arg0, (struct Data_func_ov019_0220323c_arg1 *) (&arg0->padding_59[0x547] + 0x21000));
    InvalidateEditorListItems((struct Data_func_ov019_021fc764_arg0 *) arg0);
    StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&arg0->padding_59[0x987] + 0x2000), 0);
    PositionEditorPanel_0220421c((struct Data_func_ov019_0220421c_arg0 *) arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    arg0->field_ef4c &= ~1;
    if (((u32) (arg0->field_eddc << 0x1F) >> 0x1F) != 0) {
        AnimateEditorSlotControlMove(arg0, 0, 2);
        arg0->field_eddc &= ~1;
    }
    arg0->field_4084 &= ~1;
    arg0->field_41f4 &= ~1;
    arg0->field_44d4 &= ~1;
    temp_r0 = arg0->field_2b730;
    switch (temp_r0) {
    case 0x44:
        arg0->field_2b7e8 += 1;
        break;
    case 0x1C:
        arg0->field_2b7e8 += 1;
        break;
    case 0x3F:
        arg0->field_2b7ec += 1;
        break;
    }
    ResetEditorIdleTimer((struct Data_ResetEditorIdleTimer_arg0 *) arg0);
}

