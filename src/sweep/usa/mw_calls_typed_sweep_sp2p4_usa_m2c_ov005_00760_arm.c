/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferRemainingCounter ov005_02201b84_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTransferContext_020263b8 target_020263b8
#define gMpMgr target_021a2b34
#define QueryChannelIfActive target_0201ebb8
#define Transfer_GetWord31A4 target_0202645c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetSpriteAnimationIndex();
 GetTransferContext_020263b8();
extern s32 gMpMgr;
s32 QueryChannelIfActive();
s32 Transfer_GetWord31A4();

void UpdateTransferRemainingCounter(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x25F6) != 0) {
        GetTransferContext_020263b8();
        SetSpriteAnimationIndex(((void *)arg0) + 0x28A4, (s16) (0x2A - Transfer_GetWord31A4()));
        return;
    }
    SetSpriteAnimationIndex(((void *)arg0) + 0x28A4, (s16) (0x26 - QueryChannelIfActive(gMpMgr)));
}

