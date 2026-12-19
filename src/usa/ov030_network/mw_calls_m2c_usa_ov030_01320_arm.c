/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_STEPlEnd ov030_0223d7c8_usa_m2c
#define DWCi_STEPlGet ov030_0223d8d0_usa_m2c
#define step_taskBegin5 ov030_0223d7a0_usa_m2c
#define ProcessSoundUpdateLocked target_0208bf3c
#define DWCi_TSKlForm target_02244b80
#define DWCi_TSKlDelete target_02244c28
#define step_taskEnd0 target_0223d8f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ProcessSoundUpdateLocked();
 DWCi_TSKlForm();
 DWCi_TSKlDelete();
extern s32 target_022557b0;
void step_taskEnd0();

void ov030_0223d268_usa_m2c(void) {
    ProcessSoundUpdateLocked();
}

s32 ov030_0223d0c8_usa_m2c(u32 arg0) {
    if (arg0 <= 0x39U) {
        return arg0 - 0x30;
    }
    if (arg0 <= 0x46U) {
        return arg0 - 0x37;
    }
    return arg0 - 0x57;
}

void DWCi_STEPlEnd(void) {
    M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s8 *, 0x18) = 1;
    M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s32 *, 0x14) = DWCi_TSKlForm(0, step_taskEnd0, 0, 0x78);
}

s32 DWCi_STEPlGet(void) {
    if (M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s32 *, 0x14) != 0) {
        return 1;
    }
    return 0;
}

void step_taskBegin5(s32 arg0) {
    DWCi_TSKlDelete(0, arg0);
    M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s32 *, 0x14) = 0;
}

