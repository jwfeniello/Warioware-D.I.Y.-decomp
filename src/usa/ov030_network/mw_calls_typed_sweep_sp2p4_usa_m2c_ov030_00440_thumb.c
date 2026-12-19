/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_aoss_data_init ov030_02223990_usa_m2c_sweep_sp2p4_byte
#define gAossState target_022531a8
#define AOSS_Memset target_02224eb5
#define aoss_aoss_data_init_bss_022531cc target_022531cc
#define gAossPeerMac target_02253f08
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct AossState {     /* statics of aoss */
    u8 unused_00[0x10];
    s32 error;                 /* 0x10 */
    u8 unused_14[0x10];
    const u8 *productName;     /* 0x24 sent to the access point */
    s32 productNameLength;     /* 0x28 */
    s32 wantedSecurity;        /* 0x2C */
    s32 foundSecurity;         /* 0x30 */
    u32 routerAddress;         /* 0x34 */
} AossState;

typedef struct AossStateEnd {  /* its end, from 0x20 on */
    u8 unused_20[0x1c];
    u8 reconnected;            /* 0x3C */
    u8 productInfoVersion;     /* 0x3D */
} AossStateEnd;

typedef struct AossParam {
    u16 supportedSecurity;
    u8 productInfoVersion;     /* 0x02 */
    u8 unused_03;
    u16 productNameLength;     /* 0x04 */
    u8 productName[1];         /* 0x06 */
} AossParam;

void AOSS_Memset();
extern AossState gAossState;
extern AossStateEnd target_022531c8;
extern s32 aoss_aoss_data_init_bss_022531cc;   /* from 0x24 on */
extern u8 gAossPeerMac[8];

/* Prepares an AOSS run from the caller's options. Until the access point
 * gives another one, its address is 192.168.11.1. */
void aoss_aoss_data_init(AossParam *param) {
    AOSS_Memset(gAossPeerMac, 0, 8);
    gAossState.error = 1;
    AOSS_Memset(&aoss_aoss_data_init_bss_022531cc, 0, 0x1C);
    gAossState.productName = param->productName;
    gAossState.productNameLength = (s32) param->productNameLength;
    gAossState.wantedSecurity = (s32) (0xF & param->supportedSecurity);
    target_022531c8.productInfoVersion = param->productInfoVersion;
    gAossState.foundSecurity = 0;
    gAossState.routerAddress = 0xC0A80B01;
    target_022531c8.reconnected = 0;
}
