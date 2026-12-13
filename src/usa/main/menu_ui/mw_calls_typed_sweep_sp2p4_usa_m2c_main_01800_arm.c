/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShelf main_0203d70c_usa_m2c_sweep_sp2p4_byte
#define DestructShelfDeleting main_0203d7c8_usa_m2c_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructDisplayContainer target_02012908
#define DestroyArray target_020b6020
#define DestroySoundHandle target_02005b70
#define DestructDisplayContainerBase target_02011b80
#define ReleaseShelf target_0203dc58
#define DestructShelfMedia target_0203d6e4
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 OperatorDelete_02002878();
 DestroySoundHandle();
 DestructDisplayContainerBase();
 DestructWidget_02012898();
 DestructDisplayContainer();
 ReleaseShelf();
 DestroyArray();
M2C_UNK DestructShelfMedia();
extern M2C_UNK target_020c1d70;

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_900_1_arm.c. */
M2C_UNK ** DestructShelf(M2C_UNK **arg0) {
    *arg0 = &target_020c1d70;
    ReleaseShelf();
    DestroySoundHandle(((void *)arg0) + 0x99B8);
    DestructWidget_02012898(((void *)arg0) + 0x9814);
    DestructWidget_02012898(((void *)arg0) + 0x96A4);
    DestructWidget_02012898(((void *)arg0) + 0x9534);
    DestroyArray(((void *)arg0) + 0x89B4, 8, 0x170, DestructWidget_02012898);
    DestructDisplayContainer(((void *)arg0) + 0x88DC);
    DestructDisplayContainer(((void *)arg0) + 0x8804);
    DestructWidget_02012898(((void *)arg0) + 0x8694);
    DestructWidget_02012898(((void *)arg0) + 0x8524);
    DestroyArray(((void *)arg0) + 0xE8, 0x5B, 0x174, DestructShelfMedia);
    DestructDisplayContainerBase(arg0);
    return arg0;
}

M2C_UNK ** DestructShelfDeleting(M2C_UNK **arg0) {
    *arg0 = &target_020c1d70;
    ReleaseShelf();
    DestroySoundHandle(((void *)arg0) + 0x99B8);
    DestructWidget_02012898(((void *)arg0) + 0x9814);
    DestructWidget_02012898(((void *)arg0) + 0x96A4);
    DestructWidget_02012898(((void *)arg0) + 0x9534);
    DestroyArray(((void *)arg0) + 0x89B4, 8, 0x170, DestructWidget_02012898);
    DestructDisplayContainer(((void *)arg0) + 0x88DC);
    DestructDisplayContainer(((void *)arg0) + 0x8804);
    DestructWidget_02012898(((void *)arg0) + 0x8694);
    DestructWidget_02012898(((void *)arg0) + 0x8524);
    DestroyArray(((void *)arg0) + 0xE8, 0x5B, 0x174, DestructShelfMedia);
    DestructDisplayContainerBase(arg0);
    OperatorDelete_02002878(arg0);
    return arg0;
}

