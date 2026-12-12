/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferRemainingCounter ov005_02201b84_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTransferContext_020263b8 target_020263b8
#define QueryChannelIfActive target_0201ebb8
#define Transfer_GetWord31A4 target_0202645c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetSpriteAnimationIndex();
 GetTransferContext_020263b8();
extern s32 target_021a2b34;
s32 QueryChannelIfActive();
s32 Transfer_GetWord31A4();

void UpdateTransferRemainingCounter(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x25F6) != 0) {
        GetTransferContext_020263b8();
        SetSpriteAnimationIndex(((void *)arg0) + 0x28A4, (s16) (0x2A - Transfer_GetWord31A4()));
        return;
    }
    SetSpriteAnimationIndex(((void *)arg0) + 0x28A4, (s16) (0x26 - QueryChannelIfActive(target_021a2b34)));
}

