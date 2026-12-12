/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFile_02007f28 main_02007f28_usa_relations
#define LoadPaletteData target_02007a08
#define LoadFile target_02001304
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
/* NAMES END */
typedef unsigned int u32;
#define NULL 0

typedef _Bool bool;

extern int LoadFile();
extern int FreeHeapLocked();
extern int LoadPaletteData();
extern int FindBlockPLTTAndInit();

void LoadPaletteFile_02007f28(int a0, unsigned int a1, int a2, int a3, int a4, int a5)
{
    int v1;  
    int v2;  
    unsigned int v3;  
    unsigned int v4;  
    int *v0;  

    v0 = NULL;
    v1 = LoadFile(a2, 0);
    FindBlockPLTTAndInit(v1, &v0);
    v2 = v0[2];
    if (!a5)
        a5 = v2 - a4;
    if ((unsigned int)a5 > (unsigned int)v2)
        a5 = v2;
    if (a1 & 16)
    {
        v3 = a1 & 12;
        if (v3 == 4)
            LoadPaletteData(a0, a3, v0[3], a4, a5);
        if (v3 == 8)
            LoadPaletteData(a0 + 12, a3, v0[3], a4, a5);
    }
    if (a1 & 32)
    {
        v4 = a1 & 12;
        if (v4 == 4)
            LoadPaletteData(a0 + 24, a3, v0[3], a4, a5);
        if (v4 == 8)
            LoadPaletteData(a0 + 36, a3, v0[3], a4, a5);
    }
    if (v1)
        FreeHeapLocked(v1);
    return;
}

