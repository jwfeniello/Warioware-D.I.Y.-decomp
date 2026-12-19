/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_WriteBasicHeader ov030_02211a28_usa_WriteBasicHeader
#define Strlen_020ab40c target_020ab40c
#define str_POST_s_HTTP_1_0_Content_type_application_x_www_f target_0224f560
#define DWCi_Http_WriteBasicHeader_data_0224f5b4 target_0224f5b4
#define DWCi_Http_AllocBuffer target_02211d64
#define OS_SNPrintf target_02092cfc
#define DWC_Http_Add_PostBase64Item_data_0224f5e0 target_0224f5e0
#define DWC_Http_Add_PostBase64Item_data_0224f5e4 target_0224f5e4
#define str_ALLOC_DWCnetcheck target_0224f73c
#define str_ALLOC_DWChttp target_0224f750
#define DWCi_Http_ReallocBuffer target_02211dfc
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

extern "C" int DWCi_Http_WriteBasicHeader(u8 *s) {
    char *fmt = *(int *)(s + 0x1008) ? DWCi_Http_WriteBasicHeader_data_0224f5b4 : str_POST_s_HTTP_1_0_Content_type_application_x_www_f;
    Buffer *b = (Buffer *)(s + 0x19f8);
    int host = Strlen_020ab40c((*(char **)(s + 0x1124)));
    int format = Strlen_020ab40c(fmt);
    int path = Strlen_020ab40c((*(char **)(s + 0x1128)));
    if (DWCi_Http_AllocBuffer(s, b, host + ((format - 4) + path) + 1024) != 1)
        return 1;
    int n =
        OS_SNPrintf(b->pos, b->size, fmt, (*(char **)(s + 0x1128)), (*(char **)(s + 0x1124)));
    b->pos += n;
    return 0;
}
