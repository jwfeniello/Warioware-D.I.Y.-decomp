/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordBeatSpeed ov007_021e40bc_usa_m2c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

u16 _s32_div_f();

/* Sets the animation speed of the two beat sprites to the record's BPM / 120
 * (20.12), so that they move in time with the music. */
void SetRecordBeatSpeed(RecordPlayer *player) {
    s32 speed;
    s32 bpm;
    u8 tempo;

    tempo = (u8)player->record->song.tempo;
    /* Never true: the tempo is read unsigned. */
    if (tempo == -1U) {
        bpm = RECORD_DEFAULT_BPM;
    } else {
        bpm = (tempo * 0xA) + 0x3C;
    }
    speed = (s32) _s32_div_f(bpm << 0xC, RECORD_DEFAULT_BPM);
    player->beatSprites[0].animationSpeed = speed;
    player->beatSprites[1].animationSpeed = speed;
}
