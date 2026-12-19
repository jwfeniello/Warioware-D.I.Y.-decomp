/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define cps_tcpip target_0207dddc
#define network_scavenger target_0207ea40
#define KeepVersionText target_02000b98
#define OS_GetTick target_02094654
#define OS_GetMacAddress target_02094c8c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

#define F32(o) (*(u32 *)(target_021cdb44 + (o)))

extern "C" u8 target_021cdb44[], target_021ce02c[], target_021cddac[], target_021cdcec[];
extern "C" u8 target_021cf380[], target_021ceb80[];
extern "C" u32 target_020c7960;
extern "C" void target_02000be8(void);
extern "C" void target_0207b060(void);
extern "C" void target_0207b064(void);
extern "C" void cps_tcpip(void);
extern "C" void network_scavenger(void);
extern "C" void KeepVersionText(void *);
extern "C" u64 OS_GetTick(void);
extern "C" void OS_GetMacAddress(void *);
extern "C" void OS_CreateThread(void *, void *, int, void *, int, u32);
extern "C" void OS_WakeupThreadDirect(void *);

extern "C" void main_0207b06c_usa_Function(u32 *cfg)
{
    u64 seed;
    u64 x;

    KeepVersionText((void *)target_02000be8);
    seed = ((u64)cfg[6] << 32) | cfg[5];
    if (seed == 0)
        seed = OS_GetTick();
    F32(0x68) = (u32)seed;
    F32(0x6c) = (u32)(seed >> 32);
    F32(0x70) = 0x6c078965;
    F32(0x74) = 0x5d588b65;
    F32(0x78) = 0x269ec3;
    F32(0x7c) = 0;
    if (cfg[1] != 0 && cfg[2] != 0) {
        F32(0x14) = cfg[1];
        F32(0x40) = cfg[2];
    } else {
        F32(0x14) = (u32)target_0207b060;
        F32(0x40) = (u32)target_0207b060;
    }
    F32(0x10) = cfg[0];
    *(u16 *)(target_021cdb44 + 2) = (u16)(cfg[9] ? cfg[9] : 0x5b4);
    F32(0x34) = cfg[10];
    F32(0x24) = cfg[11];
    F32(0x18) = cfg[3] ? cfg[3] : (u32)target_0207b060;
    F32(0x48) = cfg[4] ? cfg[4] : (u32)target_0207b064;
    F32(0x58) = cfg[7];
    F32(0x5c) = cfg[8];
    F32(0x30) = 0;
    F32(0x28) = 0;
    x = ((u64)F32(0x6c) << 32 | F32(0x68)) * ((u64)F32(0x74) << 32 | F32(0x70)) +
        ((u64)F32(0x7c) << 32 | F32(0x78));
    F32(0x68) = (u32)x;
    F32(0x6c) = (u32)(x >> 32);
    *(u16 *)(target_021cdb44 + 8) = (u16)((u32)(((x >> 32) * 0xf88) >> 32) + 0x400);
    OS_GetMacAddress(target_021ce02c);
    target_021cdb44[1] = 0;
    OS_CreateThread(target_021cddac, (void *)cps_tcpip, 0, target_021cf380, 0x800, target_020c7960);
    OS_CreateThread(target_021cdcec, (void *)network_scavenger, 0, target_021ceb80, 0x800, target_020c7960);
    OS_WakeupThreadDirect(target_021cddac);
    OS_WakeupThreadDirect(target_021cdcec);
}
