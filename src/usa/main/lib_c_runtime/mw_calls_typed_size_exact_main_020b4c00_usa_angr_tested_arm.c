/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetExceptionActionType main_020b4c00_usa_angr
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_20b4c00_1 {
    char field_0;
} st_20b4c00_1;

typedef struct st_20b4c00_0 {
    char padding_0[8];
    struct st_20b4c00_1 *field_8;
} st_20b4c00_0;

unsigned int GetExceptionActionType(st_20b4c00_0 *a0)
{
    unsigned char *p = (unsigned char *)a0->field_8;
    return (unsigned char)(p ? (*p & 31) : 0);
}