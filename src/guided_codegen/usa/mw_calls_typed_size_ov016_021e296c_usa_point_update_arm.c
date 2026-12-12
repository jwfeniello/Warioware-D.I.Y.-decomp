/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneDisplayControls ov016_021e296c_usa_point_update
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define ConfigureSceneDisplayWindow target_021e4064
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov016_021e296c_arg0 {
    u8 padding_0[23756];
    u32 field_5ccc;
    u32 field_5cd0;
    u8 padding_5cd4[56];
    u32 field_5d0c;
    u8 padding_5d10[364];
    u32 field_5e7c;
    u8 padding_5e80[364];
    u32 field_5fec;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK gScreens;
extern M2C_UNK target_021e53f0;
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void RestartControlAnimation(void *, u16);
void SetWidgetListVisibility(void *, s32);
void ConfigureSceneDisplayWindow(void *, u32);

void ConfigureSceneDisplayControls(struct Data_func_ov016_021e296c_arg0 *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    u32 temp_r1;

    VOL_FIELD(&gScreens, s32 *, 0x138) = (s32) ((VOL_FIELD(&gScreens, s32 *, 0x138) & ~1) | 8);
    ConfigureSceneDisplayWindow(arg0, 0U);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x1B40] + 0x4000), 1);
    SetWidgetListVisibility(&arg0->padding_0[0x1B40] + 0x4000, 0);
    arg0->field_5d0c = 0;
    arg0->field_5e7c = 0;
    arg0->field_5fec = 0;
    RestartControlAnimation(&arg0->padding_0[0x18] + 0x5C00, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e53f0, u32 *, 0x168);
        point.y = VOL_FIELD(&target_021e53f0, s32 *, 0x16C) - 0x70;
        *(struct Point *)&(arg0->field_5ccc) = point;
    }
}
