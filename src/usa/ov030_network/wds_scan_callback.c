/* DWC: hotspot data in the beacons of Nintendo Wi-Fi hotspots (WDS). */
#include "wwdiy/dwc_core.h"

typedef void (*WdsCallback)(void *);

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
    u8 data[0x70];             /* 0x50 a WdsRecord, encrypted */
} WdsBeacon;

typedef struct WdsNotice {     /* WMStartScanExCallback */
    u8 unused_00[2];
    u16 error;                 /* 0x02 0: none */
    u8 unused_04[4];
    u16 state;                 /* 0x08 5: beacons were found */
    u8 unused_0A[4];
    u16 count;                 /* 0x0E */
    WdsBeacon *beacons[16];    /* 0x10 */
} WdsNotice;

void DC_InvalidateRange(void *, u32);
void MI_CpuCopy8(const void *, void *, u32);
void CRYPTO_RC4Init(void *context, const void *key, u32 size);
void CRYPTO_RC4Encrypt(void *context, const void *data, u32 size, void *out);
void MATHi_CRC16UpdateRev(void *table, u16 *crc, const void *data, u32 size);
u16 MATH_CalcCRC16(void *table, const void *data, u32 size);
void MI_CpuFill8(void *, u8, u32);
u8 WDSGetRssi8(u8);
extern WdsWork *gWdsWork;
extern const u8 str_SDW[];

#define WDS_GAME_ID 0x857
#define WDS_CRC_SIZE 0x6e      /* the bytes of a WdsRecord before its CRC */

/* WM's scan callback: takes in the hotspots whose beacons are new (group id
 * 0x857). Their data is decrypted with "SDW" and the sender's address as the
 * key and dropped if its CRC is wrong; the 16 newest are kept. */
void WDSScanCallback(void *argument)
{
    WdsNotice *notice = argument;
    unsigned long i;
    u32 j;
    s32 known;
    u8 key[8];
    u16 crc;
    WdsRecord *record;

    DC_InvalidateRange(gWdsWork->scanBuffer, 0x400);
    if (notice->error == 0 && notice->state == 5) {
        for (i = 0; i < notice->count; i++) {
            if (notice->beacons[i]->gameInfoLength != 1 || notice->beacons[i]->ggid != WDS_GAME_ID)
                continue;
            known = 0;
            for (j = 0; j < gWdsWork->count; j++) {
                if (gWdsWork->ids[j] == notice->beacons[i]->id) {
                    known = 1;
                    break;
                }
            }
            if (known == 1)
                continue;
            MI_CpuCopy8(notice->beacons[i]->data, &gWdsWork->info[gWdsWork->next], sizeof(WdsRecord));
            MI_CpuCopy8(str_SDW, key, 4);
            MI_CpuCopy8(notice->beacons[i]->bssidTail, key + 4, 4);
            CRYPTO_RC4Init(gWdsWork->rc4, key, sizeof(key));
            CRYPTO_RC4Encrypt(gWdsWork->rc4, &gWdsWork->info[gWdsWork->next], sizeof(WdsRecord),
                              &gWdsWork->info[gWdsWork->next]);
            record = &gWdsWork->info[gWdsWork->next];
            MATHi_CRC16UpdateRev(gWdsWork->crcTable, &gWdsWork->crc, record, WDS_CRC_SIZE);
            crc = MATH_CalcCRC16(gWdsWork->crcTable, record, WDS_CRC_SIZE);
            if (crc != gWdsWork->info[gWdsWork->next].crc && gWdsWork->info[gWdsWork->next].crc != 0) {
                MI_CpuFill8(&gWdsWork->info[gWdsWork->next], 0, sizeof(WdsRecord));
                continue;
            }
            gWdsWork->rssi[gWdsWork->next] = WDSGetRssi8(notice->beacons[i]->rssi);
            gWdsWork->ids[gWdsWork->next] = notice->beacons[i]->id;
            gWdsWork->next = (gWdsWork->next + 1) % 16;
            gWdsWork->count++;
            if (gWdsWork->count > 16)
                gWdsWork->count = 16;
        }
    }
    gWdsWork->state = 2;
    if (gWdsWork->callback != 0)
        ((WdsCallback)gWdsWork->callback)(notice);
}
