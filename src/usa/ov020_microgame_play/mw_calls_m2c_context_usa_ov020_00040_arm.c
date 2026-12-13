/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSessionIntroDone ov020_021df304_usa_context
/* NAMES END */

/* ov020's sessionIntroDone (scene vtable slot 75): true from 240 ticks
 * (20.12) on. Slot B subclasses override it. */
int IsSessionIntroDone(void *play, int time) {
    if (time >= 240 * 0x1000) {
        return 1;
    }
    return 0;
}
