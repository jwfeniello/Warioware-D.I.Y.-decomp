typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern char target_020c86a8[];
extern char target_020c86fc[];
extern u8 target_020c8640[];
extern u8 target_020c8618[];
extern u8 target_020c862c[];
extern u8 target_020c86c4[];
extern u8 target_020c8670[];
extern u8 target_020c85ac[];
void target_020b1f40(void);
void target_020b1f08(void);
u32 target_020ab40c(const char *);
void *target_0200285c(u32);
void target_020b1764(void *, void *, u32);
void target_020ab428(char *, const char *);
void target_020b67e8(void *, void *, void *);
void *target_02002840(u32);
void target_020a8c44(void *, const void *, u32);
void target_020a8c64(void *, const void *, u32);
void target_02002878(void *);
void target_020b1e64(void *, const char *, const char *);
void target_020b18b4(void *);
}

struct StdException {
    void *vtbl;
    char *text[2];
};

#define THROW_MSG(msg, vt, type, dtor)                          \
    do {                                                        \
        StdException err;                                       \
        err.vtbl = target_020c8640;                             \
        u32 len_ = target_020ab40c(msg);                        \
        void *buf_ = target_0200285c(len_ + 1);                 \
        target_020b1764(err.text, buf_, 0);                     \
        target_020ab428(err.text[0], msg);                      \
        err.vtbl = vt;                                          \
        target_020b67e8(type, &err, (void *)dtor);              \
    } while (0)

// MSL basic_string<char>::replace(pos, n1, first, last).
extern "C" u32 *main_020b1ab8_usa_StringReplaceRange(u32 *self, u32 pos, u32 n1, const char *first, const char *last) {
    int isLong = (self[0] & 1) != 0;
    u32 cap, size;
    char *data;
    if (!isLong) {
        cap = 11;
        data = (char *)self + 1;
        size = (*(u8 *)self) >> 1;
    } else {
        cap = self[0] >> 1;
        size = self[1];
        data = (char *)self[2];
    }
    if (pos > size)
        THROW_MSG(target_020c86a8, target_020c8618, target_020c86c4, target_020b1f40);
    u32 cut = size - pos;
    if (!(cut < n1))
        cut = n1;
    u32 len = last - first;
    if (len > 0x7ffffffe || size - cut > 0x7ffffffe - len)
        THROW_MSG(target_020c86fc, target_020c862c, target_020c8670, target_020b1f08);
    u32 newSize = len + (size - cut);
    u32 tail = size - (pos + cut);
    if (newSize >= cap) {
        u32 newCap = (cap + 0xf) & ~0xfu;
        u32 need = newSize + 1;
        while (newCap < need)
            newCap = (newCap * 2 + 0xf) & ~0xfu;
        char *buf = (char *)target_02002840(newCap);
        if (pos != 0)
            target_020a8c44(buf, data, pos);
        target_020a8c64(buf + pos, first, last - first);
        if (tail != 0)
            target_020a8c44(buf + pos + len, data + pos + cut, tail);
        buf[newSize] = target_020c85ac[1];
        if (isLong)
            target_02002878(data);
        else
            self[0] = (self[0] & ~1u) | 1;
        self[2] = (u32)buf;
        self[1] = newSize;
        self[0] = (self[0] & 1) | (newCap << 1);
    } else {
        u32 tmp[3];
        for (u32 i = 0; i < 3; i++)
            tmp[i] = 0;
        if (tail != 0 && data + pos + len < last && last <= data + size) {
            target_020b1e64(tmp, first, last);
            if ((tmp[0] & 1) == 0)
                first = (char *)tmp + 1;
            else
                first = (char *)tmp[2];
        }
        if (tail != 0)
            target_020a8c64(data + pos + len, data + pos + cut, tail);
        target_020a8c64(data + pos, first, len);
        data[newSize] = target_020c85ac[0];
        if (isLong) {
            self[1] = newSize;
        } else {
            u8 *b = (u8 *)self;
            *b = (*b & 1) | (u8)((newSize & 0x7f) << 1);
        }
        target_020b18b4(tmp);
    }
    return self;
}
