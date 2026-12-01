/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_Sdk__NHTTPReq {
    u8 data;
};
struct Data_Sdk_anon_2318 {
    u8 pad_0[172];
    u32 size;
};
struct Data_Sdk_tagDWCi_Ndi_HTTPREQ {
    s32 id;
    s32 reason;
    void * callback;
    void * threadEvent;
    u8 pad_10[20];
};
extern M2C_UNK (*target_022566b4)(s8 *);
extern M2C_UNK target_022521a0;
extern M2C_UNK target_022521a8;
extern s32 target_022566b0;
extern s8 *(*target_022566a0)(s32, M2C_UNK);
extern s8 target_0224f120;
s32 target_02245cd0(void *, s32, s32);
s32 target_02248fb0(s32);
s32 target_02248fcc(s8 *, s8 *, s32);
s32 target_02249994(struct Data_Sdk_tagDWCi_Ndi_HTTPREQ * *, struct Data_Sdk__NHTTPReq * *, s8 *, s8 *, u32, s8 *);
s32 target_02249d3c(struct Data_Sdk_tagDWCi_Ndi_HTTPREQ *, struct Data_Sdk__NHTTPReq *);
s32 target_0224a758(s8 *, s32);
void target_02249968(struct Data_Sdk_tagDWCi_Ndi_HTTPREQ *, struct Data_Sdk__NHTTPReq *);

s32 ov030_02249e18_usa_DWCi_NdGetFileListAsync(struct Data_Sdk_anon_2318 *filelist, s32 offset, s32 num) {
    s8 *outgoing_4;
    u32 outgoing_0;
    s8 strBuf[12];
    struct Data_Sdk_tagDWCi_Ndi_HTTPREQ *hrq;
    struct Data_Sdk__NHTTPReq *req;
    s32 lenOffset;
    s32 lenNum;
    s32 lenBuf;
    s8 *pBuf;
    s8 *strOffset;
    s8 *strNum;

    lenBuf = num << 8;
    if (lenBuf < 0x80) {
        lenBuf = 0x80;
    }
    pBuf = target_022566a0(lenBuf, 4);
    if (pBuf == NULL) {
        target_022566b0 = 1;
        return 0;
    }
    lenOffset = target_0224a758(strBuf, offset);
    strOffset = target_022566a0(target_02248fb0(lenOffset) + 1, 4);
    if (strOffset == NULL) {
        target_022566b4(pBuf);
        target_022566b0 = 1;
        return 0;
    }
    strOffset[target_02248fcc(strOffset, strBuf, lenOffset)] = 0;
    lenNum = target_0224a758(strBuf, num);
    strNum = target_022566a0(target_02248fb0(lenNum) + 1, 4);
    if (strNum == NULL) {
        target_022566b4(strOffset);
        target_022566b4(pBuf);
        target_022566b0 = 1;
        return 0;
    }
    strNum[target_02248fcc(strNum, strBuf, lenNum)] = 0;
    outgoing_0 = lenBuf;
    outgoing_4 = 0;
    if (target_02249994(&hrq, &req, &target_0224f120, pBuf, outgoing_0, outgoing_4) == 0) {
        target_022566b4(strNum);
        target_022566b4(strOffset);
        target_022566b4(pBuf);
        return 0;
    }
    if ((target_02245cd0(req, (s32) &target_022521a0, (s32) strOffset) != 0) && (target_02245cd0(req, (s32) &target_022521a8, (s32) strNum) != 0)) {
        hrq->reason = 2;
        M2C_FIELD(hrq, struct Data_Sdk_anon_2318 **, 0x10) = filelist;
        M2C_FIELD(hrq, s8 **, 0x1C) = strOffset;
        M2C_FIELD(hrq, s8 **, 0x20) = strNum;
        M2C_FIELD(hrq, s32 *, 0x14) = num;
        M2C_FIELD(hrq, s8 **, 0x18) = pBuf;
        if (target_02249d3c(hrq, req) != 0) {
            return 1;
        }
        target_022566b4(strNum);
        target_022566b4(strOffset);
        target_022566b4(pBuf);
        return 0;
    }
    target_022566b4(strNum);
    target_022566b4(strOffset);
    target_022566b4(pBuf);
    target_02249968(hrq, req);
    target_022566b0 = 1;
    return 0;
}

