/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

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

extern st_2040604_0 *target_020b6384();
extern int target_020c0544;
extern int target_020c0588;
extern Pair target_020bfc00;
extern PairTable target_020c1bf4;

void main_02040604_usa_angr(unsigned int a0, st_2040604_0 *a1)
{
    st_2040604_0 *v0;

    v0 = a1;
    if (a1)
        v0 = target_020b6384(v0, &target_020c0544, &target_020c0588, -0x1);
    v0->field_164 &= ~0xc00;
    a1->field_b4 = target_020bfc00;
    a1->field_5c = target_020c1bf4.entry_48;
}
