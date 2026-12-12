/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTextKeyboardScene main_0203d70c_usa_m2c_sweep_sp2p4_byte
#define DestroyTextKeyboard main_0203d7c8_usa_m2c_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroyArray target_020b6020
#define DestroySoundHandle target_02005b70
#define DestructWidgetList_02011b80 target_02011b80
#define ReleaseTextKeyboardResources target_0203dc58
#define DestructWidget_0203d6e4 target_0203d6e4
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
 DestroySoundHandle();
 DestructWidgetList_02011b80();
 DestructWidget_02012898();
 DestructWidgetList_02012908();
 ReleaseTextKeyboardResources();
 DestroyArray();
M2C_UNK DestructWidget_0203d6e4();
extern M2C_UNK target_020c1d70;

M2C_UNK ** DestructTextKeyboardScene(M2C_UNK **arg0) {
    *arg0 = &target_020c1d70;
    ReleaseTextKeyboardResources();
    DestroySoundHandle(((void *)arg0) + 0x99B8);
    DestructWidget_02012898(((void *)arg0) + 0x9814);
    DestructWidget_02012898(((void *)arg0) + 0x96A4);
    DestructWidget_02012898(((void *)arg0) + 0x9534);
    DestroyArray(((void *)arg0) + 0x89B4, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x88DC);
    DestructWidgetList_02012908(((void *)arg0) + 0x8804);
    DestructWidget_02012898(((void *)arg0) + 0x8694);
    DestructWidget_02012898(((void *)arg0) + 0x8524);
    DestroyArray(((void *)arg0) + 0xE8, 0x5B, 0x174, DestructWidget_0203d6e4);
    DestructWidgetList_02011b80(arg0);
    return arg0;
}

M2C_UNK ** DestroyTextKeyboard(M2C_UNK **arg0) {
    *arg0 = &target_020c1d70;
    ReleaseTextKeyboardResources();
    DestroySoundHandle(((void *)arg0) + 0x99B8);
    DestructWidget_02012898(((void *)arg0) + 0x9814);
    DestructWidget_02012898(((void *)arg0) + 0x96A4);
    DestructWidget_02012898(((void *)arg0) + 0x9534);
    DestroyArray(((void *)arg0) + 0x89B4, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x88DC);
    DestructWidgetList_02012908(((void *)arg0) + 0x8804);
    DestructWidget_02012898(((void *)arg0) + 0x8694);
    DestructWidget_02012898(((void *)arg0) + 0x8524);
    DestroyArray(((void *)arg0) + 0xE8, 0x5B, 0x174, DestructWidget_0203d6e4);
    DestructWidgetList_02011b80(arg0);
    OperatorDelete_02002878(arg0);
    return arg0;
}

