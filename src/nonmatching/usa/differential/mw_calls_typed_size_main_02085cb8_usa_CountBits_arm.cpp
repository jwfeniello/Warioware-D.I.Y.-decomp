typedef unsigned int u32;

/* Retail clears the highest set bit (found with clz) until none remain. */
extern "C" int main_02085cb8_usa_CountBits(u32 x)
{
    int n = 0;
    while (x != 0) {
        u32 top = 0x80000000u;
        while ((x & top) == 0)
            top >>= 1;
        x &= ~top;
        n++;
    }
    return n;
}
