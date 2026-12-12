/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShiftRecordRuleEntries main_0202dee0_usa_loadtypes
#define WriteRuleBits target_0202d610
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef _Bool bool;

extern int WriteRuleBits();
extern int MemFill32_0209561c();

void ShiftRecordRuleEntries(u8 *a0, int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7, unsigned int a8, unsigned int a9, unsigned int a10, unsigned int a11, unsigned int a12, unsigned int a13, unsigned int a14, unsigned int a15, unsigned int a16, unsigned int a17, unsigned int a18, unsigned int a19)
{
    int iter;  
    unsigned int v0;  

    v0 = a3;
    iter = a1;
    if (a1 >= 0)
        goto LABEL_202def0;
    return;
LABEL_202def0:
    if (6 > iter)
        goto LABEL_202def8;
    return;
LABEL_202def8:
    for (; iter < 5; iter += 1)
    {
        a0[iter] = a0[1 + iter];
    }
    for (; iter < 6; iter += 1)
    {
        MemFill32_0209561c(&a0[iter], 0, 1);
        WriteRuleBits(&a0[iter], 0, 4, 0);
    }
    return;
}

