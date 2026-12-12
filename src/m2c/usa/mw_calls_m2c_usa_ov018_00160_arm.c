/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSongArrangementResources ov018_021ed494_usa_m2c
#define LoadSoundPanelPalette ov018_021ec2e4_usa_m2c
#define IsSoundSlotEnabled ov018_021ec084_usa_m2c
#define CopyGraphicsDataToVram target_02008f1c
#define ReleaseSongArrangementResources target_021eeb3c
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyGraphicsDataToVram();
 ReleaseSongArrangementResources();
extern M2C_UNK target_021a0ad0;
extern s32 gMusicEditPatternIndex;
extern s32 target_021a2c24;
extern MusicSong *gMusicEditSong;

void CallReleaseSongArrangementResources(void) {
    ReleaseSongArrangementResources();
}

/* Copies the graphics block (data, u16 size) at editor + 0x2550 into VRAM. */
void LoadSoundPanelPalette(void *editor) {
    CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(editor, s32 *, 0x2550), 0, (s32) M2C_FIELD(editor, u16 *, 0x2554));
}

/* Returns 0 or 1 when target_021a2c24 is 0 or 1; otherwise whether extra[0]
 * of the pattern being edited is set. IsArrangementBarEditable (021f7a8c)
 * makes the opposite test on a pattern of gMusicSong. */
s32 IsSoundSlotEnabled(void) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    /* (u8): retail reads the byte unsigned. */
    if ((u8)gMusicEditSong->patterns[gMusicEditPatternIndex].extra[0] != 0) {
        return 1;
    }
    return 0;
}
