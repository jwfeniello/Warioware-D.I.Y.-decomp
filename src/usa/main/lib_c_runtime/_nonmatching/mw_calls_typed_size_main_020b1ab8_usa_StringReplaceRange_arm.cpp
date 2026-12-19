/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringReplaceRange main_020b1ab8_usa_StringReplaceRange
#define MemMove target_020a8c64
#define StringReplaceRange_data_020c85ac target_020c85ac
#define MemCopyBytes target_020a8c44
#define str_basic_string_out_of_range target_020c86a8
#define str_basic_string_length_error target_020c86fc
#define StringReplaceRange_data_020c8618 target_020c8618
#define str_std_exception_std_logic_error_std_out_of_range target_020c86c4
#define str_std_exception_std_logic_error_std_length_error target_020c8670
#define DestroyMemberAt4_020b1f40 target_020b1f40
#define DestroyMemberAt4_020b1f08 target_020b1f08
#define Strlen_020ab40c target_020ab40c
#define OperatorNewArray target_0200285c
#define Construct target_020b1764
#define strcpy target_020ab428
#define ThrowException target_020b67e8
#define OperatorNew target_02002840
#define OperatorDelete_02002878 target_02002878
#define StringReplaceAll target_020b1e64
#define StringDestruct target_020b18b4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern char str_basic_string_out_of_range[];
extern char str_basic_string_length_error[];
extern u8 target_020c8640[];
extern u8 StringReplaceRange_data_020c8618[];
extern u8 target_020c862c[];
extern u8 str_std_exception_std_logic_error_std_out_of_range[];
extern u8 str_std_exception_std_logic_error_std_length_error[];
extern u8 StringReplaceRange_data_020c85ac[];
void DestroyMemberAt4_020b1f40(void);
void DestroyMemberAt4_020b1f08(void);
u32 Strlen_020ab40c(const char *);
void *OperatorNewArray(u32);
void Construct(void *, void *, u32);
void strcpy(char *, const char *);
void ThrowException(void *, void *, void *);
void *OperatorNew(u32);
void MemCopyBytes(void *, const void *, u32);
void MemMove(void *, const void *, u32);
void OperatorDelete_02002878(void *);
void StringReplaceAll(void *, const char *, const char *);
void StringDestruct(void *);
}

struct StdException {
    void *vtbl;
    char *text[2];
};

#define THROW_MSG(msg, vt, type, dtor)                          \
    do {                                                        \
        StdException err;                                       \
        err.vtbl = target_020c8640;                             \
        u32 len_ = Strlen_020ab40c(msg);                        \
        void *buf_ = OperatorNewArray(len_ + 1);                 \
        Construct(err.text, buf_, 0);                     \
        strcpy(err.text[0], msg);                      \
        err.vtbl = vt;                                          \
        ThrowException(type, &err, (void *)dtor);              \
    } while (0)

// MSL basic_string<char>::replace(pos, n1, first, last).
extern "C" u32 *StringReplaceRange(u32 *self, u32 pos, u32 n1, const char *first, const char *last) {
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
        THROW_MSG(str_basic_string_out_of_range, StringReplaceRange_data_020c8618, str_std_exception_std_logic_error_std_out_of_range, DestroyMemberAt4_020b1f40);
    u32 cut = size - pos;
    if (!(cut < n1))
        cut = n1;
    u32 len = last - first;
    if (len > 0x7ffffffe || size - cut > 0x7ffffffe - len)
        THROW_MSG(str_basic_string_length_error, target_020c862c, str_std_exception_std_logic_error_std_length_error, DestroyMemberAt4_020b1f08);
    u32 newSize = len + (size - cut);
    u32 tail = size - (pos + cut);
    if (newSize >= cap) {
        u32 newCap = (cap + 0xf) & ~0xfu;
        u32 need = newSize + 1;
        while (newCap < need)
            newCap = (newCap * 2 + 0xf) & ~0xfu;
        char *buf = (char *)OperatorNew(newCap);
        if (pos != 0)
            MemCopyBytes(buf, data, pos);
        MemMove(buf + pos, first, last - first);
        if (tail != 0)
            MemCopyBytes(buf + pos + len, data + pos + cut, tail);
        buf[newSize] = StringReplaceRange_data_020c85ac[1];
        if (isLong)
            OperatorDelete_02002878(data);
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
            StringReplaceAll(tmp, first, last);
            if ((tmp[0] & 1) == 0)
                first = (char *)tmp + 1;
            else
                first = (char *)tmp[2];
        }
        if (tail != 0)
            MemMove(data + pos + len, data + pos + cut, tail);
        MemMove(data + pos, first, len);
        data[newSize] = StringReplaceRange_data_020c85ac[0];
        if (isLong) {
            self[1] = newSize;
        } else {
            u8 *b = (u8 *)self;
            *b = (*b & 1) | (u8)((newSize & 0x7f) << 1);
        }
        StringDestruct(tmp);
    }
    return self;
}
