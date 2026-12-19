typedef unsigned char u8;
extern "C" u8 *target_021a2b90;

struct ColumnLayout {
    u8 prefix[912];
    u8 column[1];
};

extern "C" u8 *ov005_021f0b10_usa_GetTransferColumn0B10_v0(void *, int i) {
    u8 *s = target_021a2b90;
    int width = (unsigned)((ColumnLayout *)0)->column;
    int count = *(volatile int *)(s + 5760);
    u8 *result = (s + 35968) + (width * count + i * 4);
    if ((unsigned)result & 3)
        result += (4 - (unsigned)result) & 3;
    return result;
}
