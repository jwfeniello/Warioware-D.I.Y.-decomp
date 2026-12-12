/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongLengthTimeDigits ov018_021f38f0_usa_m2c_abi_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicSong target_021a2c1c
#define _s32_div_f target_020b3f68
#define ComputeRecordTempoValue target_02031e90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK SetSpriteAnimationIndex();
extern u64 target_020b3f68_pair();
extern void *gMusicSong;
s16 _s32_div_f();
s32 ComputeRecordTempoValue();

void UpdateSongLengthTimeDigits(void *arg0) {
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r4;

    temp_r0 = ComputeRecordTempoValue(gMusicSong);
    temp_r4 = temp_r0;
    if (M2C_FIELD(gMusicSong, u8 *, 2) == 0) {
        SetSpriteAnimationIndex(((void *)arg0) + 0x18CC4, 0x18F);
        SetSpriteAnimationIndex(((void *)arg0) + 0x18E34, 0x18F);
        SetSpriteAnimationIndex(((void *)arg0) + 0x18FA4, 0x18F);
        return;
    }
    SetSpriteAnimationIndex(((void *)arg0) + 0x18CC4, (s16) (_s32_div_f(temp_r0, 0x3C) + 0x185));
    temp_r1 = SECOND_REG(target_020b3f68_pair(temp_r4, 0x3C));
    SetSpriteAnimationIndex(((void *)arg0) + 0x18E34, (s16) (_s32_div_f(temp_r1, 0xA) + 0x185));
    SetSpriteAnimationIndex(((void *)arg0) + 0x18FA4, (s16) (SECOND_REG(target_020b3f68_pair(temp_r1, 0xA)) + 0x185));
}

