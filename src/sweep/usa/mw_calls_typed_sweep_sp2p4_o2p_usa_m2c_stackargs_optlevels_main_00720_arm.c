/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeChannelBuffers_0201ac50 main_0201ac50_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define ClearChannelRequests target_0201acb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern s32 *target_021a2b34;
void FreeChannelPtrIfSet_0201a9a0(s32 *, void *);
void ClearChannelRequests(void *);

void FreeChannelBuffers_0201ac50(void *arg0) {
    u32 var_r7;

    var_r7 = 0;
    do {
        FreeChannelPtrIfSet_0201a9a0(target_021a2b34, (var_r7 * 0xC) + (s32) (arg0 + 0x1520) + 4);
        var_r7 += 1;
    } while (var_r7 < 0x10U);
    ClearChannelRequests(arg0);
}

