/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitChannelRequests main_0201ac1c_usa_m2c_sweep_sp2p4_byte_s
#define ClearChannelRequests main_0201acb0_usa_m2c_sweep_sp2p4_byte_s
#define AllocChannelBuffer target_0201abd4
#define ClearChannelRequest target_0201ac98
/* NAMES END */
typedef unsigned int u32;

 AllocChannelBuffer();
 ClearChannelRequest();

void InitChannelRequests(void *arg0) {
    u32 var_r6;

    var_r6 = 0;
    do {
        AllocChannelBuffer(arg0, (void *) ((var_r6 * 0xC) + (((void *)arg0) + 0x1520)));
        var_r6 += 1;
    } while (var_r6 < 0x10U);
}

void ClearChannelRequests(void *arg0) {
    u32 var_r6;

    var_r6 = 0;
    do {
        ClearChannelRequest(arg0, (var_r6 * 0xC) + (((void *)arg0) + 0x1520));
        var_r6 += 1;
    } while (var_r6 < 0x10U);
}

