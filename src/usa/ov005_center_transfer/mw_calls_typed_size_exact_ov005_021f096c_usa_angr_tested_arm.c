/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferRecordColumnPtr ov005_021f096c_usa_angr
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct st_21f096c_0 {
    char padding_0[5576];
    unsigned int field_15c8;
} st_21f096c_0;

typedef struct Z { char pad[0x100]; int f; } Z;
extern st_21f096c_0 *target_021a2b90;

unsigned int GetTransferRecordColumnPtr(unsigned int a0, unsigned int a1)
{
    st_21f096c_0 *g = target_021a2b90;
    Z *z = 0;
    u32 p;
    p = (u32)&z->f;
    a1 = p * g->field_15c8 + a1 * 16;
    p = (u32)((u8 *)g + 0x1e58) + a1;
    if (p & 3)
        p += (4 - p) & 3;
    return p;
}
