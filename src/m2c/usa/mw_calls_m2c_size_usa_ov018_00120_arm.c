/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScoreBackgroundForTrack ov018_021ea350_usa_m2c
#define CopyGraphicsDataToVram target_02008f1c
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyGraphicsDataToVram();
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0af8;
extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */

/* Copies two graphics blocks into VRAM: the pair of (data, u16 size) fields
 * at editor + 0x2528 / 0x2564 for a melodic track, or 0x253C / 0x2578 for
 * the rhythm track. */
void LoadScoreBackgroundForTrack(void *editor) {
    if (gMusicEditTrack != 4) {
        CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(editor, s32 *, 0x2528), 0, (s32) M2C_FIELD(editor, u16 *, 0x252C));
        CopyGraphicsDataToVram(&target_021a0af8, 0, M2C_FIELD(editor, s32 *, 0x2564), 0, (s32) M2C_FIELD(editor, u16 *, 0x2568));
        return;
    }
    CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(editor, s32 *, 0x253C), 0, (s32) M2C_FIELD(editor, u16 *, 0x2540));
    CopyGraphicsDataToVram(&target_021a0af8, 0, M2C_FIELD(editor, s32 *, 0x2578), 0, (s32) M2C_FIELD(editor, u16 *, 0x257C));
}

