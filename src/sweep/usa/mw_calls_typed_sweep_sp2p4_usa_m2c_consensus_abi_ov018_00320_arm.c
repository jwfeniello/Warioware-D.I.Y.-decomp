/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongGeneratorState ov018_021f8c74_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define NextMicrogameRandomValue target_01ff8024
#define LinkCastChildToSelfAndResetPos target_021f8604
#define ShowSongGeneratorOptionPrompt1 target_021f8d38
#define ShowSongGeneratorOptionPrompt3 target_021f92bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern M2C_UNK target_01ffe200;
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *);
void LinkCastChildToSelfAndResetPos(void *);
void ShowSongGeneratorOptionPrompt1(void *);
void ShowSongGeneratorOptionPrompt3(void *);

void UpdateSongGeneratorState(void *arg0) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(arg0, u8 *, 0x650);
    switch (temp_r1) {
    case 0:
        M2C_FIELD(arg0, s8 *, 0x350E) = (s8) SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&target_01ffe200), 6));
        M2C_FIELD(arg0, s8 *, 0x350C) = (s8) SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&target_01ffe200), 3));
        ShowSongGeneratorOptionPrompt3(arg0);
        return;
    case 1:
        ShowSongGeneratorOptionPrompt1(arg0);
        return;
    default:
        LinkCastChildToSelfAndResetPos(arg0);
        return;
    }
}

