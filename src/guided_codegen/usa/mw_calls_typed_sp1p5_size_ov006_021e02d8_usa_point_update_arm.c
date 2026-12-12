/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitControlAnimAndPosition ov006_021e02d8_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021e17a0;
extern s32 ShowControlWithParams();

void InitControlAnimAndPosition(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x5438), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e17a0, s32 *, 0xF0);
        point.y = VOL_FIELD(&target_021e17a0, s32 *, 0xF4) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x54EC)) = point;
    }
}
