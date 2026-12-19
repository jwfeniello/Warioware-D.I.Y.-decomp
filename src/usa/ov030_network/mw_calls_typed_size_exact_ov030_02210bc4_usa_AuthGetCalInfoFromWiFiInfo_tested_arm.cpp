/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AuthGetCalInfoFromWiFiInfo ov030_02210bc4_usa_AuthGetCalInfoFromWiFiInfo
#define MemCopyAsm target_020956d8
#define SetIrqDisableBit target_02094b80
#define HaltForever target_02094ec0
#define DC_InvalidateRange target_02093df0
#define MI_CpuFill8 target_0209561c
#define OS_GetMacAddress target_02094c8c
#define WaitRtcCommand_c66c target_0209c6e8
#define DisableIrq target_02094b6c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
extern "C" {
extern char target_0224f388[], target_0224f390[], target_0224f398[], target_0224f3a0[],
    target_0224f3ac[], target_0224f3c8[];
void MI_CpuFill8(void *, int, int);
int target_02092cfc(void *, int, char *, ...);
void HaltForever();
void MemCopyAsm(const void *, void *, int);
void OS_GetMacAddress(u8 *);
int target_02092cbc(void *, char *, ...);
void target_02094ca8(u8 *);
int WaitRtcCommand_c66c(int *, int *);
int DisableIrq();
u8 *target_020871c0();
void DC_InvalidateRange(const void *, int);
void SetIrqDisableBit(int);
unsigned target_0220c5e4();
u8 *target_02087204(u16 *);
void target_0220c614(u8 *);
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
        target_02092cfc(out, 14, target_0224f388, *(u64 *)wifi);
    else
        target_02092cfc(out, 14, target_0224f388, *(u64 *)(wifi + 8));
    target_02092cfc(out + 14, 7, target_0224f390, *(u16 *)(wifi + 16));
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
        target_02092cbc(dest, target_0224f398, *src);
    target_02094ca8(owner);
    if (owner[0] >= 8)
        owner[0] = 1;
    target_02092cfc(out + 0x2c, 3, target_0224f398, owner[0]);
    MemCopyAsm(owner + 4, out + 0x7e, 20);
    target_02092cfc(out + 0x2f, 5, target_0224f3a0, owner[2], owner[3]);
    if (WaitRtcCommand_c66c(date, time))
        return 0;
    target_02092cfc(out + 0x34, 13, target_0224f3ac, date[0], date[1], date[2], time[0], time[1],
                    time[2]);
    int lock = DisableIrq();
    u8 *addr = target_020871c0();
    DC_InvalidateRange(addr, 6);
    if (!addr) {
        SetIrqDisableBit(lock);
        return 0;
    }
    dest = out + 0x41;
    for (i = 0; i < 6; dest += 2, i++)
        target_02092cbc(dest, target_0224f398, addr[i]);
    unsigned type = target_0220c5e4();
    if (type == 255 || type > 99)
        type = 99;
    target_02092cfc(out + 0x6f, 14, target_0224f3c8, type);
    u8 *ssid = target_02087204(&len);
    DC_InvalidateRange(ssid, 32);
    if (!ssid) {
        SetIrqDisableBit(lock);
        return 0;
    }
    MemCopyAsm(ssid, out + 0x4e, 32);
    target_0220c614(out + 0x72);
    SetIrqDisableBit(lock);
    return 1;
}
