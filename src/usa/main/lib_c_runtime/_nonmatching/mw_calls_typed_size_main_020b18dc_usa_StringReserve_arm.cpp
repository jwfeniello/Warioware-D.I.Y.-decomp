/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringReserve main_020b18dc_usa_StringReserve
#define str_basic_string_reserve_length_error target_020c864c
#define str_std_exception_std_logic_error_std_length_error target_020c8670
#define DestroyMemberAt4_020b1f08 target_020b1f08
#define Strlen_020ab40c target_020ab40c
#define OperatorNewArray target_0200285c
#define Construct target_020b1764
#define strcpy target_020ab428
#define ThrowException target_020b67e8
#define OperatorNew target_02002840
#define MemMove target_020a8c64
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern char str_basic_string_reserve_length_error[];
extern u8 target_020c8640[];
extern u8 target_020c862c[];
extern u8 str_std_exception_std_logic_error_std_length_error[];
void DestroyMemberAt4_020b1f08(void);
u32 Strlen_020ab40c(const char *);
void *OperatorNewArray(u32);
void Construct(void *, void *, u32);
void strcpy(char *, const char *);
void ThrowException(void *, void *, void *);
void *OperatorNew(u32);
void MemMove(void *, const void *, u32);
void OperatorDelete_02002878(void *);
}

struct LengthError {
    void *vtbl;
    char *text[2];
};

// MSL basic_string<char>::reserve. Short strings keep the size in byte 0
// (bit 0 = long flag) and up to 10 chars inline; long strings hold
// (capacity << 1 | 1, size, data).
extern "C" void StringReserve(u32 *self, u32 n) {
    if (n > 0x7ffffffe) {
        LengthError err;
        err.vtbl = target_020c8640;
        u32 len = Strlen_020ab40c(str_basic_string_reserve_length_error);
        void *buf = OperatorNewArray(len + 1);
        Construct(err.text, buf, 0);
        strcpy(err.text[0], str_basic_string_reserve_length_error);
        err.vtbl = target_020c862c;
        ThrowException(str_std_exception_std_logic_error_std_length_error, &err, (void *)DestroyMemberAt4_020b1f08);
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
        dst = (char *)OperatorNew(n);
        src = isLong ? (char *)self[2] : (char *)self + 1;
        newLong = 1;
    }
    MemMove(dst, src, size);
    dst[size] = 0;
    if (isLong)
        OperatorDelete_02002878(src);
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
