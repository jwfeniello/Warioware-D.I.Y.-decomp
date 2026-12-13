/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LightenPaletteColors main_02007c60_usa_LightenPaletteColors
/* NAMES END */
#include "wwdiy/scene.h"
#include "wwdiy/system.h"
typedef unsigned short u16;
typedef unsigned char u8;

/* Writes `count` colours from index `start` of `dest` as the colours of
 * `source` (from its first colour; `dest` itself from `start` when null)
 * moved towards white: each component becomes 31 - (31 - c) * scale / 32,
 * so scale 32 keeps the colour and 0 gives white. */
extern "C" void LightenPaletteColors(PaletteBuffer *dest, int start, int count, PaletteBuffer *source, int scale)
{
    u16 *out = dest->colors + start;
    u16 *in = source ? source->colors : out;
    for (int i = 0; i < count; i++) {
        int c = *in++;
        int r = (u8)COLOR_R(c);
        int g = (u8)COLOR_G(c);
        int b = (u8)COLOR_B(c);
        r = COLOR_MAX - r;
        g = COLOR_MAX - g;
        b = COLOR_MAX - b;
        r = COLOR_MAX - r * scale / 32;
        g = COLOR_MAX - g * scale / 32;
        b = COLOR_MAX - b * scale / 32;
        *out++ = ((b & 31) << 10) | ((g & 31) << 5) | (r & 31);
    }
}
