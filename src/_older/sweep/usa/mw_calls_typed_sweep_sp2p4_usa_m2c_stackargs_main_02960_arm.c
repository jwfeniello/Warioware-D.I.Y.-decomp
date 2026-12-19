/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsXmlWriteStringElement target_02055f18
#define gsXmlWriteIntElement target_020560a0
#define str_tableid_020c78b8 target_020c78b8
#define str_filter target_020c78c0
#define str_sort target_020c78c8
#define str_offset target_020c78d0
#define str_targetfilter target_020c78dc
#define str_surrounding target_020c78ec
#define str_cacheFlag target_020c78f8
#define sakeiReadOutputRecords target_020775b4
#define KeepVersionText target_02000b98
#define gsifree target_0205122c
#define SOCLi_StartupCPS target_02078254
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c77c0;
extern s32 str_tableid_020c78b8;
extern s32 str_filter;
extern s32 str_sort;
extern s32 str_offset;
extern s32 target_020c78d8;
extern s32 str_targetfilter;
extern s32 str_surrounding;
extern s32 str_cacheFlag;
extern void *target_020c7904;
s32 gsXmlWriteStringElement(u8 *, M2C_UNK *, M2C_UNK *, M2C_UNK *);
s32 gsXmlWriteIntElement(u8 *, M2C_UNK *, M2C_UNK *, s32);
s32 sakeiReadOutputRecords(void *, M2C_UNK **, s32 *, s32, s32);
s32 target_02078214(void);
void KeepVersionText(s32);
void gsifree(void *);
void target_02077458(void *, s32, s32);
void target_02077540(void *, s32, s32);
void SOCLi_StartupCPS(void);

s32 main_02077c44_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    s32 *temp_r3;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_tableid_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_filter, temp_r3);
    }
    temp_r3_2 = M2C_FIELD(temp_r4, s32 **, 0x10);
    if (temp_r3_2 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_sort, temp_r3_2);
    }
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_offset, M2C_FIELD(temp_r4, s32 *, 0x14));
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d8, M2C_FIELD(temp_r4, s32 *, 0x18));
    temp_r3_3 = M2C_FIELD(temp_r4, s32 **, 0x1C);
    if (temp_r3_3 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_targetfilter, temp_r3_3);
    }
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_surrounding, M2C_FIELD(temp_r4, s32 *, 0x20));
    target_02077540(arg0, M2C_FIELD(temp_r4, s32 *, 0x24), M2C_FIELD(temp_r4, s32 *, 0x28));
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_cacheFlag, M2C_FIELD(temp_r4, s32 *, 0x2C));
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 main_02077fcc_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    s32 *temp_r3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_tableid_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_filter, temp_r3);
    }
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d8, 1);
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 main_02078040_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    s32 outgoing_0;
    s32 *sp8;
    s32 sp4;
    s32 *temp_r4;
    s32 temp_r0;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 8);
    temp_r4 = M2C_FIELD(arg0, s32 **, 0xC);
    outgoing_0 = M2C_FIELD(temp_r3, s32 *, 4);
    temp_r0 = sakeiReadOutputRecords(arg0, &sp8, &sp4, M2C_FIELD(temp_r3, s32 *, 8), outgoing_0);
    if (temp_r0 == 0) {
        if ((sp8 != NULL) && (sp4 > 0)) {
            *temp_r4 = *sp8;
        } else {
            *temp_r4 = 0;
        }
    }
    gsifree(sp8);
    return temp_r0;
}

s32 main_020781d8_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    KeepVersionText(0x02000BC0);
    if (target_020c7904 != NULL) {
        return 0;
    }
    target_020c7904 = arg0;
    SOCLi_StartupCPS();
    return target_02078214();
}

