typedef struct Counter {
    char pad_0[2];
    short count;
    char pad_4;
    unsigned char digits[1];
} Counter;

void main_020b01ec_usa_angr(Counter *self, unsigned int len)
{
    unsigned char *first = self->digits;
    unsigned char *p = first + len - 1;
    for (;;) {
        if (*p < 9) {
            *p = *p + 1;
            return;
        }
        if (p == first) {
            *p = 1;
            self->count++;
            return;
        }
        *p-- = 0;
    }
}
