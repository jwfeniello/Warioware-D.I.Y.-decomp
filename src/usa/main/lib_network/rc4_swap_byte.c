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
