/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsRC4_swap_byte main_020531cc_usa_body
#define swap_byte main_02071460_usa_call
/* NAMES END */
/* Exchange of two bytes: the RC4 code of GameSpy's common part and of qr2
 * (serverbrowsing has its own). */

void gsRC4_swap_byte(char *a, char *b)
{
    char old = *a;

    *a = *b;
    *b = old;
}

void swap_byte(char *a, char *b)
{
    char old = *a;

    *a = *b;
    *b = old;
}
