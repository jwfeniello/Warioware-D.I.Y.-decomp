/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructAudioRecorder main_0201988c_usa_m2c_sweep_sp2p4_byte
#define DestroyChannelManager main_020198f8_usa_m2c_sweep_sp2p4_byte
#define ChannelBaseDestructor_02018698 target_02018698
#define DestroyArray target_020b6020
#define DestructBlockBase_02019878 target_02019878
#define ResetChannelManagerSlots target_02019f64
#define OperatorDelete_02002878 target_02002878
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
 OperatorDelete_02002878();
 ChannelBaseDestructor_02018698();
 ResetChannelManagerSlots();
 DestroyArray();
extern M2C_UNK target_020c09b8;
s32 DestructBlockBase_02019878();

M2C_UNK ** ConstructAudioRecorder(M2C_UNK **arg0) {
    *arg0 = &target_020c09b8;
    ResetChannelManagerSlots();
    DestroyArray(((void *)arg0) + 0xF54, 0x10, 0x5C, DestructBlockBase_02019878);
    DestroyArray(((void *)arg0) + 0x994, 0x10, 0x5C, DestructBlockBase_02019878);
    ChannelBaseDestructor_02018698(((void *)arg0) + 0x944);
    ChannelBaseDestructor_02018698(((void *)arg0) + 0x8F4);
    return arg0;
}

M2C_UNK ** DestroyChannelManager(M2C_UNK **arg0) {
    *arg0 = &target_020c09b8;
    ResetChannelManagerSlots();
    DestroyArray(((void *)arg0) + 0xF54, 0x10, 0x5C, DestructBlockBase_02019878);
    DestroyArray(((void *)arg0) + 0x994, 0x10, 0x5C, DestructBlockBase_02019878);
    ChannelBaseDestructor_02018698(((void *)arg0) + 0x944);
    ChannelBaseDestructor_02018698(((void *)arg0) + 0x8F4);
    OperatorDelete_02002878(arg0);
    return arg0;
}

