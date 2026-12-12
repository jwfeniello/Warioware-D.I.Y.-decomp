/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTilemapRectPalette main_02009578_usa_angr
#define SetTilemapCellPalette target_0200952c
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;

extern void SetTilemapCellPalette(void *, unsigned int, int, int);

void SetTilemapRectPalette(void* a0, unsigned int a1, int a2, unsigned int a3, unsigned int a4, int a5)
{
    unsigned int v0;  
    int v1;  
    int i;  
    unsigned int j;  

    v0 = a1;
    v1 = a2;
    for (i = v1; (unsigned int)i < v1 + a4; i += 1)
    {
        for (j = v0; j < v0 + a3; j += 1)
        {
            SetTilemapCellPalette(a0, j, i, a5);
        }
    }
    return;
}

