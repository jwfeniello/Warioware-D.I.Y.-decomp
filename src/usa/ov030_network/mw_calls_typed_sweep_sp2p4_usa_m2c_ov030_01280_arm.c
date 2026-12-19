/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define search_startScan ov030_0223c21c_usa_m2c_sweep_sp2p4_natural
#define DWCi_SEARCHlStop ov030_0223c250_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlSetIp ov030_0223c7dc_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlSetNetMask ov030_0223c7f8_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlSetGateway ov030_0223c814_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlSetDnsP ov030_0223c834_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlSetDnsS ov030_0223c854_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlGetSsid ov030_0223c874_usa_m2c_sweep_sp2p4_natural
#define DWCi_SETTINGlConvAddress target_0223d040
#define search_callback target_0223c348
#define WM_ReadStatus target_0209e85c
#define MemCopyAsm target_020956d8
#define MATHi_CRC16InitTableRev target_020a6238
#define DWCi_BACKUPlRead target_02214570
#define WM_Reset target_0209f018
#define WM_End target_0209f050
#define WM_StartScanEx target_0209f354
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyAsm();
 WM_ReadStatus();
 MATHi_CRC16InitTableRev();
 DWCi_BACKUPlRead();
 DWCi_SETTINGlConvAddress();
extern void *target_022557a4;
extern void *target_022557a8;
s32 WM_Reset();
s32 WM_End();
s32 WM_StartScanEx();
void * target_022438b4();
void search_callback();

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
s32 search_startScan(void) {
    if (WM_StartScanEx(search_callback, target_022557a4 + 0x1648) == 2) {
        return 1;
    }
    return 0;
}

s32 DWCi_SEARCHlStop(void) {
    M2C_FIELD(target_022557a4, s8 *, 0x1E5C) = 1;
    WM_ReadStatus(target_022557a4 + 0x168C);
    if (M2C_FIELD(target_022557a4, u16 *, 0x168C) != 2) {
        if (WM_Reset(search_callback) != 2) {
            return 0;
        }
        do {
            WM_ReadStatus(target_022557a4 + 0x168C);
        } while (M2C_FIELD(target_022557a4, u16 *, 0x168C) != 2);
        goto block_5;
    }
block_5:
    if (WM_End(search_callback) != 2) {
        return 0;
    }
    return 1;
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void ov030_0223c580_usa_m2c_sweep_sp2p4_byte(void) {
    void *temp_r0;

    temp_r0 = target_022438b4(0x6F8, 0x20);
    target_022557a8 = temp_r0;
    MATHi_CRC16InitTableRev(((void *)temp_r0) + 0x4F8, 0xA001);
    DWCi_BACKUPlRead(target_022557a8);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void DWCi_SETTINGlSetIp(M2C_UNK arg0) {
    DWCi_SETTINGlConvAddress(arg0, target_022557a8 + 0x4C0);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void DWCi_SETTINGlSetNetMask(M2C_UNK arg0) {
    DWCi_SETTINGlConvAddress(arg0, target_022557a8 + 0x4F0);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void DWCi_SETTINGlSetGateway(M2C_UNK arg0) {
    DWCi_SETTINGlConvAddress(arg0, target_022557a8 + 0x4C4);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void DWCi_SETTINGlSetDnsP(M2C_UNK arg0) {
    DWCi_SETTINGlConvAddress(arg0, target_022557a8 + 0x4C8);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void DWCi_SETTINGlSetDnsS(M2C_UNK arg0) {
    DWCi_SETTINGlConvAddress(arg0, target_022557a8 + 0x4CC);
}

void DWCi_SETTINGlGetSsid(s32 arg0) {
    MemCopyAsm(target_022557a8 + 0x440, arg0, 0x20);
}

