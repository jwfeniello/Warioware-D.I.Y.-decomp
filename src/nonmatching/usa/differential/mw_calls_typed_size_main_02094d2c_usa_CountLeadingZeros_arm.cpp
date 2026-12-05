typedef unsigned int u32;
extern "C" u32 main_02094d2c_usa_CountLeadingZeros(u32 v) {
    u32 n = 0;
    if (v == 0) return 32;
    while (!(v & 0x80000000)) { v <<= 1; n++; }
    return n;
}
