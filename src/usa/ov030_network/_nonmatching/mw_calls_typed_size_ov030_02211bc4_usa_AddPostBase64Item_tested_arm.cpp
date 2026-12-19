/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddPostBase64Item ov030_02211bc4_usa_AddPostBase64Item
#define Strlen_020ab40c target_020ab40c
#define EncodeBase64 target_0221405c
#define MI_CpuFill8 target_0209561c
#define ClearQuad_02093bcc target_02093bcc
/* NAMES END */
typedef unsigned char u8;

struct Buffer {
    char *base, *pos, *end;
    int size;
};

extern "C" {
extern char target_0224f560[], target_0224f5b4[], target_0224f5e0[], target_0224f5e4[],
    target_0224f73c[], target_0224f750[];
extern u8 *target_02252768[];
int Strlen_020ab40c(char *);
int target_02211d64(u8 *, Buffer *, int);
int target_02211dfc(u8 *, Buffer *, int);
int target_02092cfc(char *, int, char *, ...);
int EncodeBase64(void *, int, char *, int);
void MI_CpuFill8(u8 *, int, int);
void ClearQuad_02093bcc(u8 *);
void target_022127f8();
}

extern "C" int AddPostBase64Item(u8 *s, char *key, void *data, int len) {
    Buffer *b = (Buffer *)(s + 0x19f8);
    char *fmt = (*(int *)(s + 0x19f4)) ? target_0224f5e4 : target_0224f5e0;
    ++(*(int *)(s + 0x19f4));
    int encoded = EncodeBase64(data, len, 0, 0);
    int format = Strlen_020ab40c(fmt);
    int keylen = Strlen_020ab40c(key);
    int n = encoded + ((format - 2) + keylen);
    if (n > b->end - b->pos) {
        if (!target_02211dfc(s, b, n - (b->end - b->pos) + 1))
            return 1;
    }
    int wrote = target_02092cfc(b->pos, b->end - b->pos, fmt, key);
    b->pos += wrote;
    if (EncodeBase64(data, len, b->pos, b->end - b->pos - 1) < 0)
        return 1;
    b->pos += encoded;
    *b->pos = 0;
    return 0;
}
