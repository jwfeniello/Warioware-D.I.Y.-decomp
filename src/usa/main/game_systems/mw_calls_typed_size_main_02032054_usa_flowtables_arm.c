/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreRecordsEqual main_02032054_usa_flowtables
/* NAMES END */
typedef unsigned char u8;
#define NULL 0

/* The size of a creation of this kind (GetSaveRecordSize). */
#define RECORD_SIZE 0x2000

/* Returns 1 when two records (song creations, SAVE_KIND_RECORD) are equal over all RECORD_SIZE
 * bytes, 0 when they differ or `other` is null. */
int AreRecordsEqual(u8 *creation, u8 *other) {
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
    while (i < RECORD_SIZE) {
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
