/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Add_PostBase64Item ov030_02211bc4_usa_AddPostBase64Item
#define Strlen_020ab40c target_020ab40c
#define EncodeBase64 target_0221405c
#define DWC_Http_Add_PostBase64Item_data_0224f5e0 target_0224f5e0
#define DWC_Http_Add_PostBase64Item_data_0224f5e4 target_0224f5e4
#define DWCi_Http_ReallocBuffer target_02211dfc
#define OS_SNPrintf target_02092cfc
#define str_POST_s_HTTP_1_0_Content_type_application_x_www_f target_0224f560
#define DWCi_Http_WriteBasicHeader_data_0224f5b4 target_0224f5b4
#define str_ALLOC_DWCnetcheck target_0224f73c
#define str_ALLOC_DWChttp target_0224f750
#define DWCi_Http_AllocBuffer target_02211d64
#define MI_CpuFill8 target_0209561c
#define ClearQuad_02093bcc target_02093bcc
/* NAMES END */
typedef unsigned char u8;

struct Buffer {
    char *base, *pos, *end;
    int size;
};

extern "C" {
extern char str_POST_s_HTTP_1_0_Content_type_application_x_www_f[], DWCi_Http_WriteBasicHeader_data_0224f5b4[], DWC_Http_Add_PostBase64Item_data_0224f5e0[], DWC_Http_Add_PostBase64Item_data_0224f5e4[],
    str_ALLOC_DWCnetcheck[], str_ALLOC_DWChttp[];
extern u8 *target_02252768[];
int Strlen_020ab40c(char *);
int DWCi_Http_AllocBuffer(u8 *, Buffer *, int);
int DWCi_Http_ReallocBuffer(u8 *, Buffer *, int);
int OS_SNPrintf(char *, int, char *, ...);
int EncodeBase64(void *, int, char *, int);
void MI_CpuFill8(u8 *, int, int);
void ClearQuad_02093bcc(u8 *);
void target_022127f8();
}

extern "C" int DWC_Http_Add_PostBase64Item(u8 *s, char *key, void *data, int len) {
    Buffer *b = (Buffer *)(s + 0x19f8);
    char *fmt = (*(int *)(s + 0x19f4)) ? DWC_Http_Add_PostBase64Item_data_0224f5e4 : DWC_Http_Add_PostBase64Item_data_0224f5e0;
    ++(*(int *)(s + 0x19f4));
    int encoded = EncodeBase64(data, len, 0, 0);
    int format = Strlen_020ab40c(fmt);
    int keylen = Strlen_020ab40c(key);
    int n = encoded + ((format - 2) + keylen);
    if (n > b->end - b->pos) {
        if (!DWCi_Http_ReallocBuffer(s, b, n - (b->end - b->pos) + 1))
            return 1;
    }
    int wrote = OS_SNPrintf(b->pos, b->end - b->pos, fmt, key);
    b->pos += wrote;
    if (EncodeBase64(data, len, b->pos, b->end - b->pos - 1) < 0)
        return 1;
    b->pos += encoded;
    *b->pos = 0;
    return 0;
}
