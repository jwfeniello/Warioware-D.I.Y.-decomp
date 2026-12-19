/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteBasicHeader ov030_02211a28_usa_WriteBasicHeader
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

extern "C" int WriteBasicHeader(u8 *s) {
    char *fmt = *(int *)(s + 0x1008) ? target_0224f5b4 : target_0224f560;
    Buffer *b = (Buffer *)(s + 0x19f8);
    int host = Strlen_020ab40c((*(char **)(s + 0x1124)));
    int format = Strlen_020ab40c(fmt);
    int path = Strlen_020ab40c((*(char **)(s + 0x1128)));
    if (target_02211d64(s, b, host + ((format - 4) + path) + 1024) != 1)
        return 1;
    int n =
        target_02092cfc(b->pos, b->size, fmt, (*(char **)(s + 0x1128)), (*(char **)(s + 0x1124)));
    b->pos += n;
    return 0;
}
