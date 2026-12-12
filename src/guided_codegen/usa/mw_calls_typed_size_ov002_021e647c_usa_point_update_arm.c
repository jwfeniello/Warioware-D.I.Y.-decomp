/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuEntryControl ov002_021e647c_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[16];
    u8 field_20;
    u8 field_21;
    u8 padding_22[170];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_func_0204020c_arg0 {
    u8 padding_0[35128];
    u32 field_8938;
    u32 field_893c;
};
struct Data_func_ov002_021e647c_arg0 {
    u8 padding_0[133728];
    u32 field_20a60;
    u32 field_20a64;
    u8 padding_20a68[5680];
    u32 field_22098;
    u8 padding_2209c[16];
    u8 field_220ac;
    u8 field_220ad;
    u8 padding_220ae[146];
    u32 field_22140;
    u32 field_22144;
    u8 padding_22148[16];
    u32 field_22158;
    u32 field_2215c;
    u32 field_22160;
    u8 field_22164;
    u8 padding_22165[47839];
    u32 field_2dc44;
    u8 padding_2dc48[8];
    u16 field_2dc50;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ef7c0;
extern u32 target_020c0b64;
s32 target_0204020c(struct Data_func_0204020c_arg0 *);
void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);

void ShowMenuEntryControl(struct Data_func_ov002_021e647c_arg0 *arg0, s32 arg1, u16 arg2) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    u16 var_r4;
    u32 temp_r1;

    arg0->field_2dc44 = (u32) arg1;
    var_r4 = arg2;
    switch (target_020c0b64) {
    default:
        break;
    case 1:
        VOL_FIELD(arg0, s32 *, 0x22154) = 0x20;
        break;
    case 2:
    case 3:
        if ((s32) arg0->field_2dc44 < 4) {
            VOL_FIELD(arg0, s32 *, 0x22154) = 0x20;
        } else {
            VOL_FIELD(arg0, s32 *, 0x22154) = 0x10;
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        VOL_FIELD(arg0, s32 *, 0x22154) = 0x10;
        break;
    }
    target_0204020c((struct Data_func_0204020c_arg0 *) (&arg0->padding_0[0x128] + 0x18000));
    if (var_r4 == 0) {
        var_r4 = 8;
    }
    arg0->field_2dc50 = var_r4;
    outgoing_0 = 1;
    ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *) (&arg0->padding_0[0x8C] + 0x22000), 2, (s32) arg0->field_2dc50, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ef7c0, u32 *, 0xC0);
        point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0xC4) - 0x70;
        *(struct Point *)&(arg0->field_22140) = point;
    }
}
