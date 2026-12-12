/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideEditorHintAfterTimeout ov019_021ea9f0_usa_point_update
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_CopyTilemapRectangle_arg0 {
    u8 padding_0[10];
    u16 field_a;
    u16 field_c;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov019_021ea9f0_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_0220b5e0;
extern struct Data_CopyTilemapRectangle_arg0 target_021a0b20;
void CopyTilemapRectangle(struct Data_CopyTilemapRectangle_arg0 *, s32, s32, u32, u32, void *, s32, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);

void HideEditorHintAfterTimeout(struct Data_func_ov019_021ea9f0_arg0 *arg0) {
    M2C_UNK outgoing_14;
    M2C_UNK outgoing_10;
    s32 outgoing_c;
    s32 outgoing_8;
    void *outgoing_4;
    u32 outgoing_0;
    s32 temp_r1;

    if ((s32) arg0->field_f7f4 >= 0x78000) {
        outgoing_0 = 0x10;
        outgoing_4 = &arg0->padding_0[0x124] + 0x2800;
        outgoing_8 = 0;
        outgoing_c = 0;
        CopyTilemapRectangle(&target_021a0b20, 4, 7, 0x18U, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x3E8] + 0xF400), 0);
        arg0->field_f7f4 = 0;
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_0220b5e0, s32 *, 0x118);
            point.y = VOL_FIELD(&target_0220b5e0, s32 *, 0x11C) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xF844)) = point;
        }
    }
}
