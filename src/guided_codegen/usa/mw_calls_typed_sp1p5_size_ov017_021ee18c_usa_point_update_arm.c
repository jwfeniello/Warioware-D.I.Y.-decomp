/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitEditorControlAnimAndPosition ov017_021ee18c_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_02202600;
extern s32 ShowControlWithParams();

void InitEditorControlAnimAndPosition(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x1BE28), 2, 0x10, 0x10, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02202600, s32 *, 0x3A8);
        point.y = VOL_FIELD(&target_02202600, s32 *, 0x3AC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BEDC)) = point;
    }
}
