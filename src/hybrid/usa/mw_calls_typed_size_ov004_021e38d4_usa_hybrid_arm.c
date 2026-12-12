/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuSceneLayoutEntries ov004_021e38d4_usa_hybrid
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;

void target_021e396c(void *, void *, void *);

void RefreshMenuSceneLayoutEntries(void *arg0, u32 arg1) {
    switch (arg1) {
    case 0:
        target_021e396c(arg0, arg0 + 0x101D8, arg0 + 0x104B8);
        return;
    case 2:
        target_021e396c(arg0, arg0 + 0x156C0, arg0 + 0x15830);
        return;
    case 1:
        target_021e396c(arg0, arg0 + 0x114A0, arg0 + 0x11780);
        return;
    case 5:
        target_021e396c(arg0, arg0 + 0x21480, arg0 + 0x218D0);
        return;
    case 6:
        return;
    case 7:
        return;
    case 8:
        return;
    case 9:
        return;
    default:
        return;
    }
}

