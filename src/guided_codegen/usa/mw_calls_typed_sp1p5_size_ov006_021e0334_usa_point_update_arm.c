/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteEditedTextAndShowPromptState ov006_021e0334_usa_point_update
#define WriteEditedText_0203b55c target_0203b55c
#define ShowControlWithParams target_02012198
#define DrawThreeSpriteLabels target_021e1110
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021e17a0;
extern s32 ShowControlWithParams();
extern s32 WriteEditedText_0203b55c();
extern s32 DrawThreeSpriteLabels();

void WriteEditedTextAndShowPromptState(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r0;
    s32 temp_r1;

    temp_r0 = VOL_FIELD(arg0, s32 *, 0x11BE4);
    switch (temp_r0) {
    case 0:
        WriteEditedText_0203b55c(arg0 + 0x5514, arg0 + 0x10B60, 0);
        break;
    case 1:
        WriteEditedText_0203b55c(arg0 + 0x5514, arg0 + 0x10B73, 0);
        DrawThreeSpriteLabels((s32) arg0, (s32) (arg0 + 0x10B73));
        break;
    }
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x5438), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e17a0, s32 *, 0xE8);
        point.y = VOL_FIELD(&target_021e17a0, s32 *, 0xEC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x54EC)) = point;
    }
}
