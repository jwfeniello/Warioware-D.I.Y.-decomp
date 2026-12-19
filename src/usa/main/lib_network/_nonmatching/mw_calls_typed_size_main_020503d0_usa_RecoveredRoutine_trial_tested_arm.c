/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define getlocalhost main_020503d0_usa_RecoveredRoutine_v0
#define gNonport target_021cca7c
#define getlocalhost_bss_021ccaa4 target_021ccaa4
#define getlocalhost_bss_021ccab8 target_021ccab8
#define str_localhost target_020c41cc
#define getlocalhost_bss_021cca94 target_021cca94
#define SOCL_GetHostID target_0207a358_a3
#define SOC_U32to4U8 target_0207ad40_a3366970971
/* NAMES END */
/* GameSpy common: the address of this console in the form gethostbyname would
 * give it. Draft: the build uses the retail code; it differs in how the
 * results of the two address calls are passed on. */
#include "wwdiy/gamespy.h"

extern char str_localhost[];
extern GSNonportState gNonport;
/* Parts of gNonport, addressed on their own: its localAddress, addressList
 * and the host entry that starts at hostName. */
extern unsigned int getlocalhost_bss_021ccaa4;
extern unsigned int *getlocalhost_bss_021ccab8[];
extern GSHostEntry getlocalhost_bss_021cca94;
int SOCL_GetHostID(int unused0, int unused1, int unused2);

/* Returns NULL while the console has no address. */
GSHostEntry *getlocalhost(void)
{
    extern void SOC_U32to4U8(int address, unsigned int *octets);

    gNonport.hostName = str_localhost;
    gNonport.hostAliases = &gNonport.noAliases;
    gNonport.hostAddressType = 2;
    gNonport.hostAddressLength = 0;
    gNonport.hostAddressList = getlocalhost_bss_021ccab8;
    gNonport.localAddress = 0;
    SOC_U32to4U8(
        SOCL_GetHostID((int)&gNonport, (int)getlocalhost_bss_021ccab8, 0),
        &getlocalhost_bss_021ccaa4);
    if (gNonport.localAddress == 0)
        return 0;
    gNonport.addressList[0] = &getlocalhost_bss_021ccaa4;
    gNonport.hostAddressLength = 4;
    gNonport.addressList[1] = 0;
    return &getlocalhost_bss_021cca94;
}
