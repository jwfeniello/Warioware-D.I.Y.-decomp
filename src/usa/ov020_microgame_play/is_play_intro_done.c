
/* ov020's introDone (scene vtable slot 45): true from 600 ticks (20.12) on.
 * Slot B subclasses override it. */
int IsPlayIntroDone(void *play, int time) {
    if (time >= 600 * 0x1000) {
        return 1;
    }
    return 0;
}
