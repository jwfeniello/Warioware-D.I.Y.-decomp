/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteEditedTextAndShowControl_Ov002 ov002_021eceac_usa_point_update
#define ShowControlWithParams target_02012198
#define WriteEditedText_0203b55c target_0203b55c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define NULL 0

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ef7c0;
extern s32 ShowControlWithParams();
extern s32 WriteEditedText_0203b55c();
extern u8 target_021a2d5f;

void WriteEditedTextAndShowControl_Ov002(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r1;
    s32 var_r1;
    u8 *var_r2;
    u8 temp_r0;

    WriteEditedText_0203b55c(arg0 + 0x225E4, arg0 + 0x2DC30, 0);
    var_r2 = (u8*)&target_021a2d5f;
    if (var_r2 != NULL) {
        var_r1 = 0;
        do {
            temp_r0 = VOL_FIELD((arg0 + var_r1), u8 *, 0x2DC30);
            var_r1 += 1;
            *var_r2 = temp_r0;
            var_r2 += 1;
        } while (var_r1 < 0x13);
    }
    VOL_FIELD(arg0, s32 *, 0x22154) = 0x10;
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x2208C), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x1E8);
        point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x1EC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22140)) = point;
    }
}
