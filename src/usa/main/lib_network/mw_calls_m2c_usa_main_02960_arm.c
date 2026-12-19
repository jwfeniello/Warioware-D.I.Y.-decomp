/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsXmlWriteStringElement target_02055f18
#define gsXmlWriteIntElement target_020560a0
#define str_tableid_020c7524 target_020c7524
#define str_recordid_020c752c target_020c752c
#define str_tableid_020c78b8 target_020c78b8
#define sakeiFillSoapRequestFieldValues target_02076ed8
#define SOCLi_StartupCommandPacketQueue target_0207844c
#define SOCL_CreateSocket target_02078780
#define WCM_GetApMacAddress target_020871c0
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gsXmlWriteStringElement();
 gsXmlWriteIntElement();
 target_02076df8();
 sakeiFillSoapRequestFieldValues();
 target_02077458();
 target_020774cc();
extern M2C_UNK target_020c7368;
extern M2C_UNK target_020c73b0;
extern M2C_UNK target_020c7470;
extern M2C_UNK str_tableid_020c7524;
extern M2C_UNK str_recordid_020c752c;
extern M2C_UNK target_020c7650;
extern M2C_UNK target_020c7674;
extern M2C_UNK target_020c76bc;
extern M2C_UNK target_020c77c0;
extern M2C_UNK str_tableid_020c78b8;
extern M2C_UNK target_020c793c;
extern M2C_UNK target_021cd944;
extern M2C_UNK target_021cdba4;
extern s32 target_021cdb60;
extern s32 target_021cdb70;
extern s32 target_021cdb94;
extern void *target_020c7904;
s32 SOCLi_StartupCommandPacketQueue();
s32 SOCL_CreateSocket();
s32 WCM_GetApMacAddress();

void main_02077398_usa_m2c(M2C_UNK arg0) {
    target_02076df8(arg0, &target_020c7368);
}

s32 main_02077340_usa_m2c(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, s32 *, 0x18), &target_020c7470, &str_tableid_020c7524, M2C_FIELD(temp_r4, s32 *, 0));
    gsXmlWriteIntElement(M2C_FIELD(arg0, s32 *, 0x18), &target_020c7470, &str_recordid_020c752c, M2C_FIELD(temp_r4, s32 *, 4));
    sakeiFillSoapRequestFieldValues(arg0, M2C_FIELD(temp_r4, s32 *, 8), M2C_FIELD(temp_r4, s32 *, 0xC));
    return 0;
}

s32 main_02077ee4_usa_m2c(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, s32 *, 0x18), &target_020c77c0, &str_tableid_020c78b8, M2C_FIELD(temp_r4, s32 *, 0));
    target_020774cc(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 0xC), M2C_FIELD(temp_r4, s32 *, 0x10));
    return 0;
}

void main_02077d98_usa_m2c(M2C_UNK arg0) {
    target_02076df8(arg0, &target_020c76bc);
}

void main_0207841c_usa_m2c(void) {
    M2C_FIELD(&target_021cd944, s32 *, 8) = (s32) (M2C_FIELD(&target_021cd944, s32 *, 8) | 2);
}

s32 main_02078434_usa_m2c(void) {
    if (WCM_GetApMacAddress() != 0) {
        return 1;
    }
    return 0;
}

s32 main_020773c4_usa_m2c(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, s32 *, 0x18), &target_020c7470, &str_tableid_020c7524, M2C_FIELD(temp_r4, s32 *, 0));
    gsXmlWriteIntElement(M2C_FIELD(arg0, s32 *, 0x18), &target_020c7470, &str_recordid_020c752c, M2C_FIELD(temp_r4, s32 *, 4));
    return 0;
}

void main_02077e70_usa_m2c(M2C_UNK arg0) {
    target_02076df8(arg0, &target_020c7674);
}

void main_02077f78_usa_m2c(M2C_UNK arg0) {
    target_02076df8(arg0, &target_020c7650);
}

s32 main_02077dec_usa_m2c(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, s32 *, 0x18), &target_020c77c0, &str_tableid_020c78b8, M2C_FIELD(temp_r4, s32 *, 0));
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 main_02078214_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = SOCLi_StartupCommandPacketQueue(M2C_FIELD(target_020c7904, s32 *, 0x20));
    if (temp_r0 >= 0) {
        M2C_FIELD(&target_021cd944, s32 *, 0xC) = SOCL_CreateSocket(&target_020c793c);
    }
    return temp_r0;
}

void main_020783b0_usa_m2c(void) {
    target_021cdb94 = M2C_FIELD(target_020c7904, s32 *, 4);
    target_021cdb60 = M2C_FIELD(target_020c7904, s32 *, 8);
    target_021cdb70 = M2C_FIELD(target_020c7904, s32 *, 0xC);
    M2C_FIELD(&target_021cdba4, s32 *, 0) = (s32) M2C_FIELD(target_020c7904, s32 *, 0x10);
    M2C_FIELD(&target_021cdba4, s32 *, 4) = (s32) M2C_FIELD(target_020c7904, s32 *, 0x14);
    M2C_FIELD(&target_021cd944, s32 *, 8) = (s32) (M2C_FIELD(&target_021cd944, s32 *, 8) | 2);
}

void main_0207740c_usa_m2c(M2C_UNK arg0) {
    target_02076df8(arg0, &target_020c73b0);
}

