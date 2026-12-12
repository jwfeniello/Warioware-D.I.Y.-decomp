/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSelectionAndUpdate ov018_021e8f04_usa_angr
#define PlayTouchedKeyboardNote target_021e8f2c
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_21e8f04_0 {
    char padding_0[178012];
    unsigned int field_2b75c;
} st_21e8f04_0;

extern void PlayTouchedKeyboardNote(void *, void *);

void ResetSelectionAndUpdate(st_21e8f04_0 *a0, void* a1)
{
    a0->field_2b75c = 0xffffffff;
    PlayTouchedKeyboardNote(a0, a1);
    return;
}

