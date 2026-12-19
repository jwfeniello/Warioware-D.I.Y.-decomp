/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define str_offset_ov030 target_022521a0
#define str_bGlzdA target_0224f120
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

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
extern M2C_UNK str_offset_ov030;
extern M2C_UNK target_022521a8;
extern s32 target_022566b0;
extern s8 *(*target_022566a0)(s32, M2C_UNK);
extern s8 str_bGlzdA;
s32 target_02245cd0(void *, s32, s32);
s32 target_02248fb0(s32);
s32 DWCi_Ndi_encodeBASE64(s8 *, s8 *, s32);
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
    strOffset[DWCi_Ndi_encodeBASE64(strOffset, strBuf, lenOffset)] = 0;
    lenNum = target_0224a758(strBuf, num);
    strNum = target_022566a0(target_02248fb0(lenNum) + 1, 4);
    if (strNum == NULL) {
        target_022566b4(strOffset);
        target_022566b4(pBuf);
        target_022566b0 = 1;
        return 0;
    }
    strNum[DWCi_Ndi_encodeBASE64(strNum, strBuf, lenNum)] = 0;
    outgoing_0 = lenBuf;
    outgoing_4 = 0;
    if (target_02249994(&hrq, &req, &str_bGlzdA, pBuf, outgoing_0, outgoing_4) == 0) {
        target_022566b4(strNum);
        target_022566b4(strOffset);
        target_022566b4(pBuf);
        return 0;
    }
    if ((target_02245cd0(req, (s32) &str_offset_ov030, (s32) strOffset) != 0) && (target_02245cd0(req, (s32) &target_022521a8, (s32) strNum) != 0)) {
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

