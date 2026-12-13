/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveHeaders target_0205ce00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 target_02050380(s32);
s32 target_02057bc0(void *);
void target_02057464(void *);
void target_02057dc8(void *);
void target_02059da4(void *);
void target_0205be6c(void *);
void target_0205bf04(void *);
void target_0205bfe0(void *);
void target_0205c05c(void *);
void target_0205c2c4(void *);
void target_0205c430(void *);
void target_0205c708(void *);
void target_0205c7e8(void *);
void target_0205c994(void *);
void ReceiveHeaders(void *);
void target_0205d320(void *);

s32 main_02059e60_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0) {
    s32 temp_r5;

    if (M2C_FIELD(arg0, s32 *, 0x150) != 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x150) = 1;
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        target_0205be6c(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        target_0205bf04(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 2) {
        target_0205bfe0(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 3) {
        target_0205c05c(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 4) {
        target_0205c2c4(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 5) {
        target_0205c430(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 6) {
        target_0205c708(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 7) {
        target_0205c7e8(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 8) {
        target_0205c994(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 9) {
        ReceiveHeaders(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xA) {
        target_0205d320(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x12C) != 0) {
        target_02057dc8(arg0);
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x120);
    if ((M2C_FIELD(arg0, s32 *, 0x3C) == 0x12) && (temp_r5 == 0)) {
        if (target_02050380(M2C_FIELD(arg0, s32 *, 0x4C)) == 0) {
            M2C_FIELD(arg0, s32 *, 0x120) = 1;
        }
    }
    if (M2C_FIELD(arg0, s32 *, 0x120) == 0) {
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
    } else {
        target_02059da4(arg0);
        target_02057464(arg0);
        target_02057bc0(arg0);
    }
    return temp_r5;
}

