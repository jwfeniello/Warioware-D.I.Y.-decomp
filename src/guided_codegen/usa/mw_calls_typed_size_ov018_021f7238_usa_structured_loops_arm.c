/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveSongRecord ov018_021f7238_usa_structured_loops
#define CopySoundPattern target_021f719c
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern s32 CopySoundPattern();
extern u8 *gMusicSong;

void MoveSongRecord(void *arg0, s32 arg1, s32 arg2) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[272];
    } frame;

    s32 var_r4;
    s32 var_r4_2;
    u8 *temp_r2;
    u8 *temp_r2_2;

    CopySoundPattern(arg0, (M2C_UNK *) ((arg1 * 0x114) + (s32) (gMusicSong + 7)), &frame.sp0);
    if (arg1 < arg2) {
        var_r4 = arg1 + 1;
        while (var_r4 < arg2) {
            temp_r2 = gMusicSong + 7;
            CopySoundPattern(arg0, (M2C_UNK *) ((var_r4 * 0x114) + (s32) temp_r2), (M2C_UNK *) (((var_r4 - 1) * 0x114) + (s32) temp_r2));
            var_r4 += 1;
        }
        CopySoundPattern(arg0, &frame.sp0, (M2C_UNK *) (((arg2 - 1) * 0x114) + (s32) (gMusicSong + 7)));
        return;
    }
    var_r4_2 = arg1 - 1;
    while (var_r4_2 >= arg2) {
        temp_r2_2 = gMusicSong + 7;
        CopySoundPattern(arg0, (M2C_UNK *) ((var_r4_2 * 0x114) + (s32) temp_r2_2), (M2C_UNK *) (((var_r4_2 + 1) * 0x114) + (s32) temp_r2_2));
        var_r4_2 -= 1;
    }
    CopySoundPattern(arg0, &frame.sp0, (M2C_UNK *) ((arg2 * 0x114) + (s32) (gMusicSong + 7)));
}
