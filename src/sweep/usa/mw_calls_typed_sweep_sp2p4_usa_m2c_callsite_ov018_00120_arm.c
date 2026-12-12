/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicSettingSpriteFrame107 ov018_021eae58_usa_m2c_callsite_sweep_sp2p4_byte
#define SetMusicSettingSpriteFrame10C ov018_021eaeac_usa_m2c_callsite_sweep_sp2p4_byte
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define SetEntryAnimation target_02011960_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern s32 gMusicEditSong;
void  SetEntryAnimation(void *, s32, s32, s32);

void SetMusicSettingSpriteFrame107(void *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = (gMusicEditPatternIndex * 0x114) + gMusicEditSong;
    SetEntryAnimation(((void *)arg0) + 0x370C, 0, arg1 + (M2C_FIELD((temp_r3 + gMusicEditTrack), u8 *, 0x107) * 2), temp_r3);
}

void SetMusicSettingSpriteFrame10C(void *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = (gMusicEditPatternIndex * 0x114) + gMusicEditSong;
    SetEntryAnimation(((void *)arg0) + 0x387C, 0, arg1 + (M2C_FIELD((temp_r3 + gMusicEditTrack), u8 *, 0x10C) * 2), temp_r3);
}

