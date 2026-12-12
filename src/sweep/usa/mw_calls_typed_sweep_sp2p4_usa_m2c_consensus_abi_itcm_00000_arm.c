/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RandomRangeInclusive_01ff8090 itcm_01ff8090_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define RandomRangeInclusive_01ff80b4 itcm_01ff80b4_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *);

s32 RandomRangeInclusive_01ff8090(s32 *arg0, s32 arg1, s32 arg2) {
    return arg1 + SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(arg0), (arg2 - arg1) + 1));
}

s32 RandomRangeInclusive_01ff80b4(s32 *arg0, s32 arg1, s32 arg2) {
    return arg1 + SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(arg0), (arg2 - arg1) + 1));
}

