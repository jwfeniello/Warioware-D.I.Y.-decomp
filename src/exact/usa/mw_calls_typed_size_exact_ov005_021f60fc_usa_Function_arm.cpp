/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindLatestTransferRecordByDate ov005_021f60fc_usa_Function
#define sprintf target_020ab084
#define strcat target_020ab540
#define GetTransferColumnEntryPtr target_021f09b0
#define GetTransferColumn09F4 target_021f09f4
#define GetTransferColumn0B54 target_021f0b54
#define GetTransferColumn0BBC target_021f0bbc
#define DecodeClampedDate target_021eff84
#define ProcessTransferEntry target_021f0d7c
#define GetTransferBankColumn0CF0 target_021f0cf0
#define GetTransferBankColumn0D38 target_021f0d38
#define ParseTransferDate target_021de888
#define CompareDates target_021de788
#define UpdateTransferSessionCheckState target_021effe0
#define MemFill32_0209561c target_0209561c
#define strcpy target_020ab428
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_Call02026748 target_02026738
#define SetTransferRequest16C target_020267b0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 *target_021a2b90;
extern "C" char target_022082b0[];
extern "C" char target_02203ae8[];
extern "C" char target_02203af4[];
extern "C" char target_02203ae4[];
extern "C" char target_022084c8[];
extern "C" char target_022084d0[];

extern "C" u32 *GetTransferColumnEntryPtr(u8 *p, s32 i);
extern "C" u8 *GetTransferColumn09F4(u8 *p, s32 i);
extern "C" u32 *target_021f0b10(u8 *p, s32 i);
extern "C" u8 *GetTransferColumn0B54(u8 *p, s32 i);
extern "C" s32 GetTransferColumn0BBC(u8 *p, s32 i);
extern "C" void DecodeClampedDate(u8 *p, s32 *x, s32 *y, s32 *z, s32 t);
extern "C" u32 ProcessTransferEntry(u8 *p, s32 k);
extern "C" u32 *GetTransferBankColumn0CF0(u8 *p, s32 k, s32 i);
extern "C" u8 *GetTransferBankColumn0D38(u8 *p, s32 k, s32 i);
extern "C" void ParseTransferDate(s32 *x, s32 *y, s32 *z, void *s);
extern "C" s32 CompareDates(s32 a, s32 b, s32 c, s32 x, s32 y, s32 z);
extern "C" void UpdateTransferSessionCheckState(u8 *p);
extern "C" void MemFill32_0209561c(void *d, s32 v, u32 n);
extern "C" void strcpy(char *d, const char *s);
extern "C" void sprintf(char *d, const char *f, u32 v);
extern "C" void strcat(char *d, const char *s);
extern "C" void *GetTransferContext_020263b8(void);
extern "C" void Transfer_Call02026748(void *o, void *a, void *b, void *c);
extern "C" void SetTransferRequest16C(void *o, void *buf, void *d, u32 n);

struct Rec { u8 pad[0x15]; u8 data[0xb0 - 0x15]; };
#define G target_021a2b90

#define GS32(g, o) (*(s32 *)((g) + (o)))

extern "C" s32 FindLatestTransferRecordByDate(u8 *p)
{
    u8 *g = G;
    s32 x, y, z;
    char tmp[16];
    void *o;
    char *buf;
    const char *str;
    u32 v, n, m;
    s32 idx;

    idx = GS32(g, 0xf88);


    if (idx < 0)
        goto fail;
    x = 0;
    y = 0;
    z = 0;
    v = 0;
    n = 0;
    m = 0;
    buf = (char *)(g + 0x1da8);
    str = target_022082b0;
    switch (GS32(g, 0xf64)) {
    case 0:
        str = target_02203ae8;
        v = *GetTransferColumnEntryPtr(p, idx);
        n = *GetTransferColumn09F4(p, idx);
        break;
    case 1:
        str = target_02203af4;
        v = *target_021f0b10(p, idx);
        n = *GetTransferColumn0B54(p, idx);
        DecodeClampedDate(p, &x, &y, &z, GetTransferColumn0BBC(p, idx));
        break;
    case 2: {
        u8 *h;
        str = target_02203ae4;
        n = ProcessTransferEntry(p, GS32(g, 0xf94));
        v = *GetTransferBankColumn0CF0(p, GS32(G, 0xf94), idx);
        m = *GetTransferBankColumn0D38(p, GS32(G, 0xf94), idx);
        h = G;
        ParseTransferDate(&x, &y, &z, ((Rec *)(h + 0x1a64))[GS32(h, 0xf94)].data);
        break;
    }
    }
    if (x != 0 && x != 0x7d0) {
        u8 *h = G;
        if (CompareDates(GS32(h, 0x754) + 0x7d0, GS32(h, 0x758), GS32(h, 0x75c), x, y, z) < 0) {
            UpdateTransferSessionCheckState(p);
            goto fail;
        }
    }
    MemFill32_0209561c(buf, 0, 0xb0);
    strcpy(buf, str);
    if (n > 0x3e7)
        n = 0x3e7;
    sprintf(tmp, target_022084c8, n);
    strcat(buf, tmp);
    if (m != 0) {
        sprintf(tmp, target_022084d0, m);
        strcat(buf, tmp);
    }
    *(u32 *)(buf + 0xac) = v;
    o = GetTransferContext_020263b8();
    Transfer_Call02026748(o, buf + 0x88, buf + 0x93, buf + 0x9e);
    SetTransferRequest16C(o, buf, p + 0x39fb4, 0x111f4);
    return 1;
fail:
    return 0;
}

