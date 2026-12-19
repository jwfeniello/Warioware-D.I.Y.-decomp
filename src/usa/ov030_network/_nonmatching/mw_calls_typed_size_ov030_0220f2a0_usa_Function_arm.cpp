/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WDSScanCallback ov030_0220f2a0_usa_Function
#define gWdsWork target_02252734
#define MI_CpuCopy8 target_020956d8
#define DC_InvalidateRange target_02093df0
#define CRYPTO_RC4Init target_020780d0
#define CRYPTO_RC4Encrypt target_02078160
#define MATHi_CRC16UpdateRev target_020a627c
#define MATH_CalcCRC16 target_020a6360
#define MI_CpuFill8 target_0209561c
#define WDSGetRssi8 target_0220f28c
#define str_SDW target_0224bd08
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef void (*WdsCallback)(u8 *);

typedef struct WdsBeacon {     /* of the WMBssDesc in the notice */
    u8 unused_00[2];
    u16 rssi;
    u8 unused_04[2];
    u8 bssidTail[4];           /* 0x06 */
    u8 unused_0A[0x36];
    u16 gameInfoLength;        /* 0x40 */
    u8 unused_42[2];
    u32 ggid;                  /* 0x44 */
    u16 id;                    /* 0x48 of the sender's data */
    u8 unused_4A[6];
    u8 data[0x70];             /* 0x50 encrypted */
} WdsBeacon;

extern "C" {
void DC_InvalidateRange(void *, u32);
void MI_CpuCopy8(const void *, void *, u32);
void CRYPTO_RC4Init(void *context, void *key, u32 size);                  /* RC4 key */
void CRYPTO_RC4Encrypt(void *context, void *data, u32 size, void *out);      /* RC4 */
void MATHi_CRC16UpdateRev(void *, void *, void *, u32);
u32 MATH_CalcCRC16(void *, void *, u32);
void MI_CpuFill8(void *, u32, u32);
u16 WDSGetRssi8(u8);
extern WdsWork *gWdsWork;
extern u8 str_SDW[];
}

#define BEACON(i) (*(WdsBeacon **)(notice + 0x10 + (i) * 4))
#define NEXT_INFO(work) ((work)->info[(work)->next])

/* WM's scan callback: keeps the new hotspot data out of the beacons (group
 * id 0x857), decrypted with "SDW" and the sender's address and checked. */
extern "C" void WDSScanCallback(u8 *notice)
{
    u8 key[8];
    u32 i, j;

    DC_InvalidateRange(gWdsWork->scanBuffer, 0x400);
    if (*(u16 *)(notice + 2) == 0 && *(u16 *)(notice + 8) == 5) {
        for (i = 0; i < *(u16 *)(notice + 0xe); i++) {
            WdsBeacon *beacon = BEACON(i);
            WdsWork *work;
            u8 *info;
            s32 known;
            u32 storedCrc, crc;

            if (beacon->gameInfoLength != 1 || beacon->ggid != 0x857)
                continue;
            work = gWdsWork;
            known = 0;
            for (j = 0; j < work->count; j++) {
                if (work->ids[j] == beacon->id) {
                    known = 1;
                    break;
                }
            }
            if (known == 1)
                continue;
            work = gWdsWork;
            MI_CpuCopy8(beacon->data, NEXT_INFO(work), 0x70);
            MI_CpuCopy8(str_SDW, key, 4);
            MI_CpuCopy8(BEACON(i)->bssidTail, key + 4, 4);
            CRYPTO_RC4Init(gWdsWork->rc4, key, 8);
            work = gWdsWork;
            CRYPTO_RC4Encrypt(work->rc4, NEXT_INFO(work), 0x70, NEXT_INFO(work));
            work = gWdsWork;
            info = NEXT_INFO(work);
            MATHi_CRC16UpdateRev(work->crcTable, &work->crc, info, 0x6e);
            crc = MATH_CalcCRC16(gWdsWork->crcTable, info, 0x6e);
            work = gWdsWork;
            storedCrc = *(u16 *)((u8 *)work + work->next * 0x70 + 0x13b6);  /* at 0x6E of the info */
            if (crc != storedCrc && storedCrc != 0) {
                MI_CpuFill8(NEXT_INFO(work), 0, 0x70);
                continue;
            }
            {
                u16 rssi = WDSGetRssi8((u8)BEACON(i)->rssi);
                work->rssi[work->next] = rssi;
            }
            work = gWdsWork;
            work->ids[work->next] = BEACON(i)->id;
            work = gWdsWork;
            work->next = (s32)(work->next + 1) % 16;
            gWdsWork->count++;
            work = gWdsWork;
            if ((s32)work->count > 0x10)
                work->count = 0x10;
        }
    }
    gWdsWork->state = 2;
    {
        WdsCallback callback = (WdsCallback)gWdsWork->callback;

        if (callback != 0)
            callback(notice);
    }
}
