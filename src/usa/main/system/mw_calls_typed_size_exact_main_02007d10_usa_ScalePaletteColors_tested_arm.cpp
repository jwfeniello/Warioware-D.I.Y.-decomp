/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScalePaletteColors main_02007d10_usa_ScalePaletteColors
/* NAMES END */
#include "wwdiy/scene.h"
#include "wwdiy/system.h"
typedef unsigned short u16;
typedef unsigned char u8;

/* Writes `count` colours from index `start` of `dest` as the colours of
 * `source` (from its first colour; `dest` itself from `start` when null)
 * scaled towards black: each component becomes c * scale / 32, so scale
 * 32 keeps the colour and 0 gives black. */
extern "C" void ScalePaletteColors(PaletteBuffer *dest, int start, int count, PaletteBuffer *source, int scale)
{
    u16 *out = dest->colors + start;
    u16 *in = source ? source->colors : out;
    for (int i = 0; i < count; i++) {
        int c = *in++;
        int r = (u8)COLOR_R(c);
        int g = (u8)COLOR_G(c);
        int b = (u8)COLOR_B(c);
        r = r * scale / 32;
        g = g * scale / 32;
        b = b * scale / 32;
        *out++ = ((b & 31) << 10) | ((g & 31) << 5) | (r & 31);
    }
}
