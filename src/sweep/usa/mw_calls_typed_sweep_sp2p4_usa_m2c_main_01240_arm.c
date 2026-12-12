/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneObject main_020284c0_usa_m2c_sweep_sp2p4_byte
#define ConstructResourceHandle target_0200138c
#define ConstructStreamBaseVirtual target_02028464
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ConstructResourceHandle();
 ConstructStreamBaseVirtual();
extern M2C_UNK target_020c0d54;
extern M2C_UNK target_020c0d74;
extern M2C_UNK target_020c0dd0;

void * ConstructSceneObject(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x38);
    ConstructStreamBaseVirtual(arg0, &target_020c0d54);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c0d74;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c0dd0;
    return arg0;
}

