/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroySceneObject main_02045da8_usa_m2c_sweep_sp2p4_byte
#define DestroySoundSceneObject main_02045df8_usa_m2c_sweep_sp2p4_byte
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OperatorDelete_02002878();
 DestroySoundHandle();
 DestroyMemberAt20();
extern M2C_UNK target_020c2244;
extern M2C_UNK target_020c94f4;

M2C_UNK ** DestroySceneObject(M2C_UNK **arg0) {
    *arg0 = &target_020c2244;
    M2C_FIELD(&target_020c94f4, s8 *, 0x258) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x25C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x260) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x264) = 0;
    M2C_FIELD(&target_020c94f4, s8 *, 0x259) = 1;
    DestroySoundHandle(((void *)arg0) + 0xC0);
    DestroyMemberAt20(((void *)arg0) + 0x24);
    return arg0;
}

M2C_UNK ** DestroySoundSceneObject(M2C_UNK **arg0) {
    *arg0 = &target_020c2244;
    M2C_FIELD(&target_020c94f4, s8 *, 0x258) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x25C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x260) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x264) = 0;
    M2C_FIELD(&target_020c94f4, s8 *, 0x259) = 1;
    DestroySoundHandle(((void *)arg0) + 0xC0);
    DestroyMemberAt20(((void *)arg0) + 0x24);
    OperatorDelete_02002878(arg0);
    return arg0;
}

