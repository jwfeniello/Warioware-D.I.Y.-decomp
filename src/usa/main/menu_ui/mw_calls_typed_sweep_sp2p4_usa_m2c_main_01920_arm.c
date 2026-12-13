/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTutorialBalloon main_02043f0c_usa_m2c_sweep_sp2p4_byte
#define DeleteTutorialBalloon main_02043fe8_usa_m2c_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructImageBuffer target_01ff81fc
#define DestructDisplayContainer target_02012908
#define DestroyArray target_020b6020
#define FreeTextStringBuffer target_0200c05c
#define DestructDisplayContainerBase target_02011b80
#define ReleaseTutorialBalloon target_02044530
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 DestructImageBuffer();
 OperatorDelete_02002878();
 FreeTextStringBuffer();
 DestructDisplayContainerBase();
 DestructWidget_02012898();
 DestructDisplayContainer();
 ReleaseTutorialBalloon();
 DestroyArray();
extern M2C_UNK target_020c2164;

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_960_1_arm.c. */
M2C_UNK ** DestructTutorialBalloon(M2C_UNK **arg0) {
    *arg0 = &target_020c2164;
    ReleaseTutorialBalloon();
    FreeTextStringBuffer(((void *)arg0) + 0x1390);
    DestroyArray(((void *)arg0) + 0xF18, 3, 0x170, DestructWidget_02012898);
    DestructDisplayContainer(((void *)arg0) + 0xE40);
    DestroyArray(((void *)arg0) + 0xB60, 2, 0x170, DestructWidget_02012898);
    DestructDisplayContainer(((void *)arg0) + 0xA88);
    DestructWidget_02012898(((void *)arg0) + 0x918);
    DestructWidget_02012898(((void *)arg0) + 0x7A8);
    DestructWidget_02012898(((void *)arg0) + 0x638);
    DestructDisplayContainer(((void *)arg0) + 0x560);
    DestructWidget_02012898(((void *)arg0) + 0x3F0);
    DestructWidget_02012898(((void *)arg0) + 0x280);
    DestructDisplayContainer(((void *)arg0) + 0x1A8);
    DestructImageBuffer(((void *)arg0) + 0x150);
    DestructImageBuffer(((void *)arg0) + 0x128);
    DestructImageBuffer(((void *)arg0) + 0x100);
    DestructImageBuffer(((void *)arg0) + 0xD8);
    DestructDisplayContainerBase(arg0);
    return arg0;
}

M2C_UNK ** DeleteTutorialBalloon(M2C_UNK **arg0) {
    *arg0 = &target_020c2164;
    ReleaseTutorialBalloon();
    FreeTextStringBuffer(((void *)arg0) + 0x1390);
    DestroyArray(((void *)arg0) + 0xF18, 3, 0x170, DestructWidget_02012898);
    DestructDisplayContainer(((void *)arg0) + 0xE40);
    DestroyArray(((void *)arg0) + 0xB60, 2, 0x170, DestructWidget_02012898);
    DestructDisplayContainer(((void *)arg0) + 0xA88);
    DestructWidget_02012898(((void *)arg0) + 0x918);
    DestructWidget_02012898(((void *)arg0) + 0x7A8);
    DestructWidget_02012898(((void *)arg0) + 0x638);
    DestructDisplayContainer(((void *)arg0) + 0x560);
    DestructWidget_02012898(((void *)arg0) + 0x3F0);
    DestructWidget_02012898(((void *)arg0) + 0x280);
    DestructDisplayContainer(((void *)arg0) + 0x1A8);
    DestructImageBuffer(((void *)arg0) + 0x150);
    DestructImageBuffer(((void *)arg0) + 0x128);
    DestructImageBuffer(((void *)arg0) + 0x100);
    DestructImageBuffer(((void *)arg0) + 0xD8);
    DestructDisplayContainerBase(arg0);
    OperatorDelete_02002878(arg0);
    return arg0;
}

