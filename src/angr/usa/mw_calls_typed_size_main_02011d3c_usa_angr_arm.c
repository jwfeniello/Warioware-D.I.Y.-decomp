/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAllNodeEntries main_02011d3c_usa_angr
#define ResetNodeAndUpdate target_02089b3c
#define DynamicCast target_020b6384
#define GetEntryAt target_0201168c
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_201168c_0 {
    char padding_0[200];
    struct st_201168c_1 *field_c8;
    unsigned int field_cc;
} st_201168c_0;

typedef struct st_201168c_1 {
    unsigned int field_0;
} st_201168c_1;

extern int ResetNodeAndUpdate(unsigned int *);
extern int DynamicCast(int *, int *, int *, int);
extern int target_020c0544;
extern int target_020c0594;
extern void * GetEntryAt(void *, unsigned int);
extern void SetEntryAnimation(void *, int, int);

void ResetAllNodeEntries(st_201168c_0 *a0, unsigned int a1, unsigned int a2, unsigned int a3)
{
    unsigned int i;  
    unsigned int v2;  
    unsigned int v0;  

    v0 = a3;
    for (i = 0; i < a0->field_cc; i += 1)
    {
        v2 = GetEntryAt(a0, i);
        if (v2)
            v2 = DynamicCast(v2, &target_020c0544, &target_020c0594, -0x1);
        SetEntryAnimation(v2, 1, 0);
        ResetNodeAndUpdate(v2 + 232);
    }
    return;
}

