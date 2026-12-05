typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern char target_020c864c[];
extern u8 target_020c8640[];
extern u8 target_020c862c[];
extern u8 target_020c8670[];
void target_020b1f08(void);
u32 target_020ab40c(const char *);
void *target_0200285c(u32);
void target_020b1764(void *, void *, u32);
void target_020ab428(char *, const char *);
void target_020b67e8(void *, void *, void *);
void *target_02002840(u32);
void target_020a8c64(void *, const void *, u32);
void target_02002878(void *);
}

struct LengthError {
    void *vtbl;
    char *text[2];
};

// MSL basic_string<char>::reserve. Short strings keep the size in byte 0
// (bit 0 = long flag) and up to 10 chars inline; long strings hold
// (capacity << 1 | 1, size, data).
extern "C" void main_020b18dc_usa_StringReserve(u32 *self, u32 n) {
    if (n > 0x7ffffffe) {
        LengthError err;
        err.vtbl = target_020c8640;
        u32 len = target_020ab40c(target_020c864c);
        void *buf = target_0200285c(len + 1);
        target_020b1764(err.text, buf, 0);
        target_020ab428(err.text[0], target_020c864c);
        err.vtbl = target_020c862c;
        target_020b67e8(target_020c8670, &err, (void *)target_020b1f08);
    }
    int isLong = (self[0] & 1) != 0;
    u32 size, cap;
    if (isLong) {
        cap = self[0] >> 1;
        size = self[1];
    } else {
        cap = 11;
        size = (*(u8 *)self) >> 1;
    }
    if (n < size)
        n = size;
    if (n + 1 <= 11)
        n = 11;
    else
        n = (n + 0x10) & ~0xfu;
    if (n == cap)
        return;
    char *dst;
    char *src;
    int newLong;
    if (n == 11) {
        dst = (char *)self + 1;
        src = (char *)self[2];
        newLong = 0;
    } else {
        dst = (char *)target_02002840(n);
        src = isLong ? (char *)self[2] : (char *)self + 1;
        newLong = 1;
    }
    target_020a8c64(dst, src, size);
    dst[size] = 0;
    if (isLong)
        target_02002878(src);
    self[0] = (self[0] & ~1u) | (newLong & 1);
    if (!newLong) {
        u8 *b = (u8 *)self;
        *b = (*b & 1) | (u8)((size & 0x7f) << 1);
    } else {
        self[1] = size;
        self[2] = (u32)dst;
        self[0] = (self[0] & 1) | (n << 1);
    }
}
