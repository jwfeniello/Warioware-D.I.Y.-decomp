/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupAndDrawResource ov002_021e8b3c_usa_m2c_abi_sweep_sp2p4_natural_s
#define GetDateTimeFields target_0200131c
#define DrawDateDigits target_021e8bb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK GetDateTimeFields();
void DrawDateDigits();

/* Splits the day number `date` into its fields (GetDateTimeFields; the
 * defaults 1 for the second and third suggest year, month and day) and
 * draws them with the two given sprites, when both are set. */
void LookupAndDrawResource(void *scene, u16 date, void *first, M2C_UNK *second) {
    void *year;
    void *month;
    void *day;
    s32 extra;

    if ((first != NULL) && (second != NULL)) {
        year = NULL;
        extra = 0;
        month = (void *)1;
        day = (void *)1;
        GetDateTimeFields(date, &year, &month, &day, &extra);
        DrawDateDigits(scene, year, month, day, first, second);
    }
}
