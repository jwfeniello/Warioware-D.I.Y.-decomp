/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetObjectKindLabelText main_0203cccc_usa_angr
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct Sub {
    char pad0[0x4d0];
    unsigned int mode;
    int kind;
    char pad4d8[0x154];
    unsigned char flag;
} Sub;

typedef struct Obj {
    char pad0[0xb000];
    Sub sub;
} Obj;

extern int GetMessageString(int *, int);
extern int gMessageBank;

int GetObjectKindLabelText(Obj *a0)
{
    int r;
    if (a0->sub.mode == 0)
        r = GetMessageString(&gMessageBank, a0->sub.kind + 26);
    else
        r = GetMessageString(&gMessageBank, 31);
    if (a0->sub.flag) {
        if (a0->sub.kind == 0)
            return GetMessageString(&gMessageBank, 29);
        if (a0->sub.kind == 1)
            return GetMessageString(&gMessageBank, 30);
    }
    return r;
}