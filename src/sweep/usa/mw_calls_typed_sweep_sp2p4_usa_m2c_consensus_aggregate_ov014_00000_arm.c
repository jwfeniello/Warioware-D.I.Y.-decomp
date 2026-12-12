/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferChannelControl ov014_021ded04_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern s32 target_021a2c10;
extern s32 target_021a2c18;
extern s32 target_021a2c28;
extern u8 target_021a2b6e;
void ShowControlWithParams(void *, s32, s32, s32, u8);
void target_021defd8(void *);

void ShowTransferChannelControl(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x74) != 0x1C) {
        target_021a2c10 = 0;
        target_021a2c18 = 1;
        target_021a2c28 = 0;
        target_021a2b6e = 0;
    }
    target_021defd8(arg0);
    ShowControlWithParams(arg0 + 0x69C4, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x6a78) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

