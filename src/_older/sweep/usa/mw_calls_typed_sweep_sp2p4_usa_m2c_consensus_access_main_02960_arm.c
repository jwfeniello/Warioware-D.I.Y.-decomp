/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiSearchForRecordsFillSoapRequest main_02077c44_usa_m2c_consensus_access_sweep_sp2p4_calls
#define sakeiGetRandomRecordFillSoapRequest main_02077fcc_usa_m2c_consensus_access_sweep_sp2p4_calls
#define str_ns1_020c77c0 target_020c77c0
#define gsXmlWriteStringElement target_02055f18
#define gsXmlWriteIntElement target_020560a0
#define str_tableid_020c78b8 target_020c78b8
#define str_filter target_020c78c0
#define str_max target_020c78d8
#define sakeiFillSoapRequestFieldNames target_02077458
#define str_sort target_020c78c8
#define str_offset target_020c78d0
#define str_targetfilter target_020c78dc
#define str_surrounding target_020c78ec
#define str_cacheFlag target_020c78f8
#define sakeiFillSoapRequestOwnerIds target_02077540
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 str_ns1_020c77c0;
extern s32 str_tableid_020c78b8;
extern s32 str_filter;
extern s32 str_sort;
extern s32 str_offset;
extern s32 str_max;
extern s32 str_targetfilter;
extern s32 str_surrounding;
extern s32 str_cacheFlag;
s32 gsXmlWriteStringElement();
s32 gsXmlWriteIntElement();
void sakeiFillSoapRequestFieldNames();
void sakeiFillSoapRequestOwnerIds();

s32 sakeiSearchForRecordsFillSoapRequest(void *arg0) {
    s32 *temp_r3;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_tableid_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_filter, temp_r3);
    }
    temp_r3_2 = M2C_FIELD(temp_r4, s32 **, 0x10);
    if (temp_r3_2 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_sort, temp_r3_2);
    }
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_offset, M2C_FIELD(temp_r4, s32 *, 0x14));
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_max, M2C_FIELD(temp_r4, s32 *, 0x18));
    temp_r3_3 = M2C_FIELD(temp_r4, s32 **, 0x1C);
    if (temp_r3_3 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_targetfilter, temp_r3_3);
    }
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_surrounding, M2C_FIELD(temp_r4, s32 *, 0x20));
    sakeiFillSoapRequestOwnerIds(arg0, M2C_FIELD(temp_r4, s32 *, 0x24), M2C_FIELD(temp_r4, s32 *, 0x28));
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_cacheFlag, M2C_FIELD(temp_r4, s32 *, 0x2C));
    sakeiFillSoapRequestFieldNames(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 sakeiGetRandomRecordFillSoapRequest(void *arg0) {
    s32 *temp_r3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_tableid_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_filter, temp_r3);
    }
    gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &str_ns1_020c77c0, &str_max, 1);
    sakeiFillSoapRequestFieldNames(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

