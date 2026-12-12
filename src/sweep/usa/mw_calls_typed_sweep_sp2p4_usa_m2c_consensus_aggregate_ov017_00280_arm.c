/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationSourceSelectorAndRefresh ov017_021f9d1c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SeekControlAnimationToEnd target_0200e360
#define OpenAnimationSourceSelector target_021f9a68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
u32 SeekControlAnimationToEnd(void *);
void OpenAnimationSourceSelector(void *);

void OpenAnimationSourceSelectorAndRefresh(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0xf88c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    OpenAnimationSourceSelector(arg0);
    SeekControlAnimationToEnd(arg0 + 0x32D0);
}

