/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickMenuEntryBadgeDelay ov002_021e54e0_usa_pair_copies
#define gNoCallback target_020bfc00
#define RefreshMenuStatPanel target_021eae70
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_func_ov002_021e54e0_arg0 {
    u8 padding_0[187474];
    u8 field_2dc52;
    u8 padding_2dc53[33];
    u32 field_2dc74;
};
struct Data_func_ov002_021e54e0_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
};
struct Data_func_ov002_021eae70_arg0 {
    u8 padding_0[69848];
    u32 field_110d8;
    u32 field_110dc;
    u8 padding_110e0[117618];
    u8 field_2dc52;
    u8 field_2dc53;
};
extern M2C_UNK gNoCallback;
typedef struct { u32 first, second; } RecoveredPair;
void RefreshMenuStatPanel(struct Data_func_ov002_021eae70_arg0 *, s32);

void TickMenuEntryBadgeDelay(struct Data_func_ov002_021e54e0_arg0 *arg0, struct Data_func_ov002_021e54e0_arg1 *arg1) {
    u32 temp_r3;
    u8 temp_r3_2;

    temp_r3 = arg0->field_2dc74;
    if (temp_r3 != 0) {
        arg0->field_2dc74 = temp_r3 - 1;
        return;
    }
    temp_r3_2 = arg0->field_2dc52 | 0x40;
    arg0->field_2dc52 = temp_r3_2;
    if (((u32) (temp_r3_2 << 0x18) >> 0x1F) == 0) {
        RefreshMenuStatPanel((struct Data_func_ov002_021eae70_arg0 *) arg0, 1);
    }
    *(RecoveredPair *)&arg1->field_5c = *(const RecoveredPair *)&gNoCallback;
}

