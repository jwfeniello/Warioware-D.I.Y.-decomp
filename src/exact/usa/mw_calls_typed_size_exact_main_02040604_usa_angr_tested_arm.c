/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWidgetHighlightState main_02040604_usa_angr
#define DynamicCast target_020b6384
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Pair {
    u32 a;
    u32 b;
} Pair;

typedef struct st_2040604_0 {
    char padding_0[92];
    Pair field_5c;
    char padding_64[80];
    Pair field_b4;
    char padding_bc[168];
    u16 field_164;
} st_2040604_0;

typedef struct PairTable {
    char padding_0[0x48];
    Pair entry_48;
} PairTable;

extern st_2040604_0 *DynamicCast();
extern int target_020c0544;
extern int target_020c0588;
extern Pair gNoCallback;
extern PairTable target_020c1bf4;

void ResetWidgetHighlightState(unsigned int a0, st_2040604_0 *a1)
{
    st_2040604_0 *v0;

    v0 = a1;
    if (a1)
        v0 = DynamicCast(v0, &target_020c0544, &target_020c0588, -0x1);
    v0->field_164 &= ~0xc00;
    a1->field_b4 = gNoCallback;
    a1->field_5c = target_020c1bf4.entry_48;
}
