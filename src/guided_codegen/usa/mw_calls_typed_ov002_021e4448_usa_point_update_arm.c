/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowShopRecordResultPrompt ov002_021e4448_usa_point_update
#define PlaySoundEffect target_02005ba4
#define ShowControlWithParams target_02012198
#define SaveRecordAndUpdateControls target_020400f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ef7c0;
void PlaySoundEffect(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void SaveRecordAndUpdateControls(void *);

void ShowShopRecordResultPrompt(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    PlaySoundEffect(arg0 + 0x120, 9);
    M2C_FIELD(arg0, u8 *, 0x59) = (u8) ((M2C_FIELD(arg0, u8 *, 0x59) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    SaveRecordAndUpdateControls(arg0 + 0x18128);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x2208C, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, s32 *, 0x2A8);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x2AC) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x22140)) = point;
    }
}
