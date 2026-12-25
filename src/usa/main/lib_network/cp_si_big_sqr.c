/* CPS's big numbers: squaring. Digits have 16 bits, the lowest first. */
#include "wwdiy/net_stack.h"

int count_digits(const u16 *digits, int n);    /* without the leading zeros */
void CPSi_big_add_part(u16 *dst, u32 value, int at, int n);
void MI_CpuFill8(void *dst, u8 value, u32 size);

/* The largest product of two digits that can still be doubled (they reach
 * 0xFFFE0001). */
#define DOUBLES_SAFELY(product) ((product) <= 0x7fff8000)

/* dst = src * src, cut to n digits: first the squares of the digits, then
 * twice the product of every pair. */
void CPSi_big_sqr(u16 *dst, const u16 *src, int n)
{
    int length = count_digits(src, n);
    int doubleLength = length * 2;
    int j;
    int at;
    int i;
    u32 product;

    if (doubleLength < n)
        MI_CpuFill8(dst + doubleLength, 0, (n - doubleLength) * 2);
    {
        int digit;
        int place;

        for (digit = 0; digit < length; digit++) {
            u32 square;

            place = digit * 2;
            if (place >= n)
                break;
            square = (u32)src[digit] * src[digit];
            dst[place] = (u16)square;
            if (place == n - 1)
                break;
            dst[place + 1] = (u16)(square >> 16);
        }
    }
    for (i = 0; i < length; i++) {
        for (j = i + 1; j < length && (at = i + j) < n; j++) {
            product = (u32)src[j] * src[i];
            if (DOUBLES_SAFELY(product)) {
                CPSi_big_add_part(dst, product * 2, at, n);
            } else {
                CPSi_big_add_part(dst, product, at, n);
                CPSi_big_add_part(dst, product, at, n);
            }
        }
    }
}
