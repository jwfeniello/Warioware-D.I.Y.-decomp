/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCursorPositionFromTable ov015_021e0c9c_usa_point_update
#define gSaveManagerHigh target_021cad24
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[188];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_func_ov015_021e0c9c_arg0 {
    u8 padding_0[90400];
    u32 field_16120;
    u32 field_16124;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_020ca010;
extern M2C_UNK gSaveManagerHigh;
extern M2C_UNK target_021e3040;
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);

void SetCursorPositionFromTable(struct Data_func_ov015_021e0c9c_arg0 *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    u32 temp_r1;

    VOL_FIELD(VOL_FIELD(&gSaveManagerHigh, void **, 0xB2C), s8 *, 0xA5) = 2;
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *) (&arg0->padding_0[0x6C] + 0x16000), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e3040, u32 *, 0x98);
        point.y = VOL_FIELD(&target_021e3040, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(arg0->field_16120) = point;
    }
}
