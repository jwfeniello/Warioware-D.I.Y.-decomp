/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSubMode3 ov005_021ea534_usa_angr
#define ShowTransferSelectionDialog_021ea6ac target_021ea6ac
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_21ea534_0 {
    char padding_0[9708];
    unsigned int field_25ec;
} st_21ea534_0;

extern void ShowTransferSelectionDialog_021ea6ac(void *, void *);

void SetTransferSubMode3(st_21ea534_0 *a0, void* a1)
{
    a0->field_25ec = 3;
    ShowTransferSelectionDialog_021ea6ac(a0, a1);
    return;
}

