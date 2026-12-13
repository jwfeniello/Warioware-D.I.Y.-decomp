/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferTimeExpired ov005_021f0800_usa_m2c_callsite_sweep_sp2p4_natural_s
#define GetActiveTransferEntry target_021f0910_a2
#define GetTransferTimeRemaining target_021efc98
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern void *target_021a2b90;
void *  GetActiveTransferEntry(s32, s32);
void GetTransferTimeRemaining(u32, s32 *, s32 *, s32 *, s32 *);

s32 IsTransferTimeExpired(u32 arg0) {
    s32 *outgoing_0;
    s32 spC;
    s32 sp8;
    s32 sp4;

    if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) <= 0) {
        return 0;
    }
    spC = 0;
    sp8 = 0;
    sp4 = 0;
    outgoing_0 = GetActiveTransferEntry((s32) arg0, 0);
    GetTransferTimeRemaining(arg0, &spC, &sp8, &sp4, outgoing_0);
    if ((spC <= 0) && (sp8 <= 0) && (sp4 <= 0)) {
        return 1;
    }
    return 0;
}

