/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RedrawScoreGridAndHideNotes ov018_021e6fd4_usa_m2c_sweep_sp2p4_natural_s
#define CopyTilemapRectangle target_0200906c
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

CopyTilemapRectangle();
extern M2C_UNK target_021a0ae4;
extern s32 gMusicEditTrack;

#define NOTE_WIDGETS 0xB08C /* 127 note sprite controls of 0x170 bytes */
#define WIDGET_SIZE 0x170

/* Copies the score background (the melodic or the rhythm version, from
 * editor + 0x259c or 0x25b0) into the tilemap target_021a0ae4, then clears
 * bit 0 of the byte at +0x40 of each note sprite control. */
void RedrawScoreGridAndHideNotes(u8 *editor) {
    u8 *widget;
    s32 i;
    u8 flags;
    void *tiles;

    if (gMusicEditTrack != 4) {
        tiles = editor + 0x259C;
    } else {
        tiles = editor + 0x25B0;
    }
    CopyTilemapRectangle(&target_021a0ae4, 2, 1, 0x1C, 0x13, tiles, 0, 0);
    i = 0;
    do {
        widget = (i * WIDGET_SIZE) + (editor + NOTE_WIDGETS);
        flags = widget[0x40];
        i += 1;
        widget[0x40] = flags & ~1;
    } while (i < 0x7F);
}
