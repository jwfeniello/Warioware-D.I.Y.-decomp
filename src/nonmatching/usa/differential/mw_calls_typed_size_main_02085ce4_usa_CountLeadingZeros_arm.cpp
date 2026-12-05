typedef unsigned int u32;

extern "C" int main_02085ce4_usa_CountLeadingZeros(u32 x)
{
    int n = 0;
    u32 bit = 0x80000000u;
    while (bit != 0 && (x & bit) == 0) {
        n++;
        bit >>= 1;
    }
    return n;
}
