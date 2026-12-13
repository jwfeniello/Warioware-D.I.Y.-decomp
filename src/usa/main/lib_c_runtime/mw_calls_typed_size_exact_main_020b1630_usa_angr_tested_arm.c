/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetDoubleSignBit main_020b1630_usa_angr
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;

/* Sign bit of a double (high word lives in r1). */
unsigned int GetDoubleSignBit(double x)
{
    return ((unsigned int *)&x)[1] & 0x80000000;
}
