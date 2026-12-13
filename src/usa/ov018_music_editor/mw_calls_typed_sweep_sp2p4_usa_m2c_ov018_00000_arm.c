/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundSubPanel ov018_021dfc1c_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 SetControlVisibility();
 SetEntryAnimation();

/* Shows the picker: clears bit 7 of its flags, resets widgets458[36] and
 * shows [37] for a melodic track, or resets widgets3EB0[43] and shows [44]
 * for the rhythm track. */
void ShowSoundSubPanel(MusicInstrumentPicker *picker) {
    u8 flags;

    flags = picker->base.flags;
    if (picker->track != MUSIC_RHYTHM_TRACK) {
        picker->base.flags = (u8) (flags & ~0x80);
        SetEntryAnimation((s32) &picker->widgets458[36], 0, 0);
        SetControlVisibility((s32) &picker->widgets458[37], 1);
        return;
    }
    picker->base.flags = (u8) (flags & ~0x80);
    SetEntryAnimation((s32) &picker->widgets3EB0[43], 0, 0);
    SetControlVisibility((s32) &picker->widgets3EB0[44], 1);
}
