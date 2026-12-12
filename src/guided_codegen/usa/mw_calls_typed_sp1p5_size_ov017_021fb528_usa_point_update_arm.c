/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitEditorControlPositionAndHide ov017_021fb528_usa_point_update
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_02205524;
extern s32 ActivateButtonAndPlaySound();

void InitEditorControlPositionAndHide(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg0, s32 *, 0x44) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02205524, s32 *, 0x328);
        point.y = VOL_FIELD(&target_02205524, s32 *, 0x32C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x94)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
}
