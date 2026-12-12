/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvertDialAngleToTempo ov027_021e1174_usa_global_field
#define _s32_div_f target_020b3f68
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;

extern int _s32_div_f();

struct SharedState {
    unsigned char padding[0xB2C];
    unsigned char *entry;
};
extern struct SharedState gSaveManagerHigh;

int ConvertDialAngleToTempo(int a1, int a2)
{
  return 120 * _s32_div_f(30720 * a2 / 2048, 10 * gSaveManagerHigh.entry[0x101] + 60);
}
