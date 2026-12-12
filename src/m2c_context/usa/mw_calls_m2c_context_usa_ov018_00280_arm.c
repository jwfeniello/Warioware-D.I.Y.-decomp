/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsArrangementBarEditable ov018_021f7a8c_usa_context
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_021a2c24;
extern u8 *gMusicSong;

s32 IsArrangementBarEditable(s32 arg0, s32 arg1) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(((arg1 * 0x114) + (s32) gMusicSong), u8 *, 0x116) == 0) {
        return 1;
    }
    return 0;
}

