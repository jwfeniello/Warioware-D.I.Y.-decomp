/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionNumberDisplayByDigits ov002_021eae08_usa_call_order
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_21eae08_0 {
    char padding_0[20];
    unsigned short field_14;
} st_21eae08_0;

extern int SetControlVisibility();
extern int _s32_div_f();

void PositionNumberDisplayByDigits(unsigned int a0, st_21eae08_0 *a1, int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7)
{
    unsigned int i;  
    unsigned long long v1;  

    if (a1)
        goto LABEL_21eae14;
    return;
LABEL_21eae14:
    i = 0;
    if (a2 != -0x1)
    {
        for (; 0 < a2; i += 1)
        {
            v1 = _s32_div_f(a2, 10);
            a2 = v1;
        }
    }
    else
    {
        i = 1;
    }
    a1->field_14 = 40 - (i - 1) * 8;
    SetControlVisibility(a1, 1);
    return;
}
