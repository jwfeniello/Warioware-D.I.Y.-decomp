/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_OBJlFormGx ov030_022443a0_usa_m2c_sweep_sp2p4_natural
#define DWCi_QUElPopBack target_02242908
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_022428b0();
 DWCi_QUElPopBack();
 target_02244208();
extern s32 target_022438b4();
extern void *target_0225580c;
extern void *target_02255810;

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_600_1_arm.c. */
void ov030_022441c0_usa_m2c_sweep_sp2p4_byte(void) {
    void *temp_r0;

    temp_r0 = target_022438b4(0x10, 4);
    M2C_FIELD(temp_r0, s32 *, 0) = 0;
    M2C_FIELD(temp_r0, void **, 4) = (void *) (((void *)temp_r0) + 8);
    M2C_FIELD(temp_r0, void **, 8) = temp_r0;
    M2C_FIELD(temp_r0, s32 *, 0xC) = 0;
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_600_1_arm.c. */
void DWCi_OBJlFormGx(s32 arg0) {
    DWCi_QUElPopBack(M2C_FIELD((target_0225580c + (arg0 * 4)), s32 *, 0x800));
}

void ov030_0224465c_usa_m2c_sweep_sp2p4_natural(u32 arg0) {
    s32 var_r4;

    var_r4 = 0;
    target_02244208();
    if (arg0 >= (u32) (target_02255810 + 0x1A0)) {
        var_r4 = 1;
    }
    target_022428b0(M2C_FIELD(((var_r4 * 0x1A0) + (s32) target_02255810), s32 *, 0x19C), arg0);
}

