/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsPlayIntroDone ov020_021df278_usa_context
/* NAMES END */

/* ov020's introDone (scene vtable slot 45): true from 600 ticks (20.12) on.
 * Slot B subclasses override it. */
int IsPlayIntroDone(void *play, int time) {
    if (time >= 600 * 0x1000) {
        return 1;
    }
    return 0;
}
