/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AuthGetCalInfoFromWiFiInfo ov030_02210bc4_usa_AuthGetCalInfoFromWiFiInfo
#define OS_SNPrintf target_02092cfc
#define MemCopyAsm target_020956d8
#define str_02x_ov030 target_0224f398
#define SetIrqDisableBit target_02094b80
#define str_013llu target_0224f388
#define HaltForever target_02094ec0
#define OS_SPrintf target_02092cbc
#define DC_InvalidateRange target_02093df0
#define str_03u target_0224f390
#define str_02x_02x target_0224f3a0
#define str_02d_02d_02d_02d_02d_02d target_0224f3ac
#define str_02d_0000000_00 target_0224f3c8
#define MI_CpuFill8 target_0209561c
#define OS_GetMacAddress target_02094c8c
#define OS_GetOwnerInfo target_02094ca8
#define WaitRtcCommand_c66c target_0209c6e8
#define DisableIrq target_02094b6c
#define WCM_GetApMacAddress target_020871c0
#define WCM_GetApEssid target_02087204
#define DWC_AC_GetApSpotInfo target_0220c614
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
extern "C" {
extern char str_013llu[], str_03u[], str_02x_ov030[], str_02x_02x[],
    str_02d_02d_02d_02d_02d_02d[], str_02d_0000000_00[];
void MI_CpuFill8(void *, int, int);
int OS_SNPrintf(void *, int, char *, ...);
void HaltForever();
void MemCopyAsm(const void *, void *, int);
void OS_GetMacAddress(u8 *);
int OS_SPrintf(void *, char *, ...);
void OS_GetOwnerInfo(u8 *);
int WaitRtcCommand_c66c(int *, int *);
int DisableIrq();
u8 *WCM_GetApMacAddress();
void DC_InvalidateRange(const void *, int);
void SetIrqDisableBit(int);
unsigned target_0220c5e4();
u8 *WCM_GetApEssid(u16 *);
void DWC_AC_GetApSpotInfo(u8 *);
}
#pragma optimize_for_size off

extern "C" int AuthGetCalInfoFromWiFiInfo(u8 *out, u8 *wifi) {
    int i;
    u8 owner[84];
    int date[4], time[3];
    u8 mac[6];
    u16 len;
    MI_CpuFill8(out, 0, 148);
    if (*(u64 *)wifi)
        OS_SNPrintf(out, 14, str_013llu, *(u64 *)wifi);
    else
        OS_SNPrintf(out, 14, str_013llu, *(u64 *)(wifi + 8));
    OS_SNPrintf(out + 14, 7, str_03u, *(u16 *)(wifi + 16));
    if (!*(volatile u8 *)0x27ffe0c)
        HaltForever();
    MemCopyAsm((void *)0x27ffe0c, out + 0x15, 4);
    if (!*(volatile u8 *)0x27ffe10)
        HaltForever();
    MemCopyAsm((void *)0x27ffe10, out + 0x1a, 2);
    out[0x1d] = '0';
    OS_GetMacAddress(mac);
    u8 *src = mac, *dest = out + 0x1f;
    for (i = 0; i < 6; i++, dest += 2, src++)
        OS_SPrintf(dest, str_02x_ov030, *src);
    OS_GetOwnerInfo(owner);
    if (owner[0] >= 8)
        owner[0] = 1;
    OS_SNPrintf(out + 0x2c, 3, str_02x_ov030, owner[0]);
    MemCopyAsm(owner + 4, out + 0x7e, 20);
    OS_SNPrintf(out + 0x2f, 5, str_02x_02x, owner[2], owner[3]);
    if (WaitRtcCommand_c66c(date, time))
        return 0;
    OS_SNPrintf(out + 0x34, 13, str_02d_02d_02d_02d_02d_02d, date[0], date[1], date[2], time[0], time[1],
                    time[2]);
    int lock = DisableIrq();
    u8 *addr = WCM_GetApMacAddress();
    DC_InvalidateRange(addr, 6);
    if (!addr) {
        SetIrqDisableBit(lock);
        return 0;
    }
    dest = out + 0x41;
    for (i = 0; i < 6; dest += 2, i++)
        OS_SPrintf(dest, str_02x_ov030, addr[i]);
    unsigned type = target_0220c5e4();
    if (type == 255 || type > 99)
        type = 99;
    OS_SNPrintf(out + 0x6f, 14, str_02d_0000000_00, type);
    u8 *ssid = WCM_GetApEssid(&len);
    DC_InvalidateRange(ssid, 32);
    if (!ssid) {
        SetIrqDisableBit(lock);
        return 0;
    }
    MemCopyAsm(ssid, out + 0x4e, 32);
    DWC_AC_GetApSpotInfo(out + 0x72);
    SetIrqDisableBit(lock);
    return 1;
}
