/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreComicsEqual main_020321e8_usa_flowtables
/* NAMES END */
typedef unsigned char u8;
#define NULL 0

/* The size of a creation of this kind (GetSaveRecordSize). */
#define COMIC_SIZE 0x3800

/* Returns 1 when two comics (SAVE_KIND_COMIC) are equal over all COMIC_SIZE
 * bytes, 0 when they differ or `other` is null. */
int AreComicsEqual(u8 *creation, u8 *other) {
    int i;
    u8 *a;
    u8 *b;
    u8 byteB;
    u8 byteA;

    a = creation;
    b = other;
    if (b == NULL) {
        return 0;
    }
    i = 0;
    while (i < COMIC_SIZE) {
        byteB = *b;
        b += 1;
        byteA = *a;
        a += 1;
        if (byteB != byteA) {
            return 0;
        }
        i += 1;
    }
    return 1;
}
