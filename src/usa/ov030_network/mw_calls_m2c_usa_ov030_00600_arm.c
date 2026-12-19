/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_BTNlEnd ov030_02229764_usa_m2c
#define DWCi_BTNlSet ov030_022297a8_usa_m2c
#define button_taskStart1 ov030_02229938_usa_m2c
#define DWCi_TSKlChangeFunc target_02244c20
#define button_taskMain target_02229988
#define button_taskEnd target_02229b14
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_TSKlChangeFunc();
extern void *target_02255668;
void button_taskMain();
void button_taskEnd();

void DWCi_BTNlEnd(void) {
    M2C_FIELD(target_02255668, s8 *, 0x19) = 1;
    DWCi_TSKlChangeFunc(M2C_FIELD(target_02255668, s32 *, 0xC), button_taskEnd);
}

void DWCi_BTNlSet(s8 arg0) {
    if (M2C_FIELD(target_02255668, s8 *, 0x16) == -1) {
        M2C_FIELD(target_02255668, s8 *, 0x16) = arg0;
    }
}

void button_taskStart1(s32 arg0) {
    M2C_FIELD(target_02255668, s8 *, 0x16) = -1;
    M2C_FIELD(target_02255668, u16 *, 0x14) = (u16) (M2C_FIELD(target_02255668, u16 *, 0x14) + 1);
    if ((u32) M2C_FIELD(target_02255668, u16 *, 0x14) < 4U) {
        return;
    }
    M2C_FIELD(target_02255668, u16 *, 0x14) = 0U;
    DWCi_TSKlChangeFunc(arg0, button_taskMain);
}

