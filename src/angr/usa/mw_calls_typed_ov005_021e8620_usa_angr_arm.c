/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferMode0 ov005_021e8620_usa_angr
#define ShowTransferChoiceMessage target_021e8788
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_21e8620_0 {
    char padding_0[9704];
    unsigned int field_25e8;
} st_21e8620_0;

extern void ShowTransferChoiceMessage(void *, int);

void SetTransferMode0(st_21e8620_0 *a0, int a1)
{
    a0->field_25e8 = 0;
    ShowTransferChoiceMessage(a0, a1);
    return;
}

