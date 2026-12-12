/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateEntryAndResetCursor ov011_021e0578_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_func_ov011_021e0578_arg0 {
    u8 padding_0[86204];
    u8 field_150bc;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021e5b20;
void RestartControlAnimation(void *, u16);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void ActivateEntryAndResetCursor(struct Data_func_ov011_021e0578_arg0 *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    if (arg0->field_150bc == 0) {
        arg0->field_150bc = 1;
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
        VOL_FIELD(arg1, s32 *, 0xC) = 0;
        arg0->padding_0[0x58] |= 0x80;
        RestartControlAnimation(arg1, 8U);
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_021e5b20, s32 *, 0x30);
            point.y = VOL_FIELD(&target_021e5b20, s32 *, 0x34) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg1, s32 *, 0xB4)) = point;
        }
    }
}
