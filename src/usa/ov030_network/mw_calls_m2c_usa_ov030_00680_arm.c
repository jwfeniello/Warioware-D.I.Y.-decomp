
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0222b92c();
 target_0222d298();
extern void *target_022556bc;
extern void *target_022556c0;

void ov030_0222ce50_usa_m2c(s8 arg0) {
    if (arg0 == M2C_FIELD(target_022556c0, s8 *, 0x62)) {
        return;
    }
    target_0222d298(arg0, 1);
    target_0222d298(M2C_FIELD(target_022556c0, s8 *, 0x62), 0);
    M2C_FIELD(target_022556c0, s8 *, 0x62) = arg0;
}

void ov030_0222b3a8_usa_m2c(s8 arg0) {
    if (arg0 == M2C_FIELD(target_022556bc, s8 *, 0x11F)) {
        return;
    }
    target_0222b92c(arg0, 1);
    target_0222b92c(M2C_FIELD(target_022556bc, s8 *, 0x11F), 0);
    M2C_FIELD(target_022556bc, s8 *, 0x11F) = arg0;
}

