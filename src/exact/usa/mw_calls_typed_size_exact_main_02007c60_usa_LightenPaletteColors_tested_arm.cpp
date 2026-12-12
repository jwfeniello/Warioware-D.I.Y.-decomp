/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LightenPaletteColors main_02007c60_usa_LightenPaletteColors
/* NAMES END */
typedef unsigned short u16;
typedef unsigned char u8;
struct Palette { int pad; u16 *colors; };

extern "C" void LightenPaletteColors(Palette *dest, int start, int count, Palette *source, int scale)
{
    u16 *out = dest->colors + start;
    u16 *in = source ? source->colors : out;
    for (int i = 0; i < count; i++) {
        int c = *in++;
        int r = (u8)(c & 31);
        int g = (u8)((c >> 5) & 31);
        int b = (u8)((c >> 10) & 31);
        r = 31 - r;
        g = 31 - g;
        b = 31 - b;
        r = 31 - r * scale / 32;
        g = 31 - g * scale / 32;
        b = 31 - b * scale / 32;
        *out++ = ((b & 31) << 10) | ((g & 31) << 5) | (r & 31);
    }
}
