/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeShutdown main_02076534_usa_m2c
#define sakeiCheckHttpResult main_02076928_usa_m2c
#define sakeiFreeRequest main_0207691c_usa_m2c
#define sakeiCheckSakeResult main_02076954_usa_m2c
#define strcmp target_020ab570
#define gsifree target_0205122c
#define sakeiGetHeaderValueInt target_020767e4
#define gsXmlWriteStringElement target_02055f18
#define sakeiFillSoapRequestFieldValues target_02076ed8
#define OS_SNPrintf target_02092cfc
#define str_Sake_File_Result target_020c70d8
#define str_Sake_File_Id target_020c70ec
#define str_Success target_020c7120
#define str_SecretKeyInvalid target_020c7128
#define str_ServiceDisabled target_020c713c
#define str_DatabaseUnavailable target_020c714c
#define str_LoginTicketInvalid target_020c7160
#define str_LoginTicketExpired target_020c7174
#define str_TableNotFound target_020c7188
#define str_RecordNotFound target_020c7198
#define str_FieldNotFound target_020c71a8
#define str_FieldTypeInvalid target_020c71b8
#define str_NoPermission target_020c71cc
#define str_RecordLimitReached target_020c71dc
#define str_AlreadyRated target_020c71f0
#define str_NotRateable target_020c7200
#define str_NotOwned target_020c720c
#define str_FilterInvalid target_020c7218
#define str_SortInvalid target_020c7228
#define str_TargetFilterInvalid target_020c7234
#define str_http_s_sake_gs_nintendowifi_net_SakeStorageServe target_020c726c
#define str_tableid_020c7524 target_020c7524
#define str_recordid_020c752c target_020c752c
#define gsXmlReadChildAsInt target_02056984
#define sakeiSoapCallback target_02076b54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gsifree();
 target_02053858();
 gsXmlWriteStringElement();
 sakeiGetHeaderValueInt();
 target_02076df8();
 sakeiFillSoapRequestFieldValues();
 OS_SNPrintf();
extern M2C_UNK str_Sake_File_Result;
extern M2C_UNK str_Sake_File_Id;
extern M2C_UNK str_Success;
extern M2C_UNK str_SecretKeyInvalid;
extern M2C_UNK str_ServiceDisabled;
extern M2C_UNK str_DatabaseUnavailable;
extern M2C_UNK str_LoginTicketInvalid;
extern M2C_UNK str_LoginTicketExpired;
extern M2C_UNK str_TableNotFound;
extern M2C_UNK str_RecordNotFound;
extern M2C_UNK str_FieldNotFound;
extern M2C_UNK str_FieldTypeInvalid;
extern M2C_UNK str_NoPermission;
extern M2C_UNK str_RecordLimitReached;
extern M2C_UNK str_AlreadyRated;
extern M2C_UNK str_NotRateable;
extern M2C_UNK str_NotOwned;
extern M2C_UNK str_FilterInvalid;
extern M2C_UNK str_SortInvalid;
extern M2C_UNK str_TargetFilterInvalid;
extern M2C_UNK str_http_s_sake_gs_nintendowifi_net_SakeStorageServe;
extern M2C_UNK target_020c738c;
extern M2C_UNK target_020c7470;
extern M2C_UNK str_tableid_020c7524;
extern M2C_UNK str_recordid_020c752c;
extern s32 target_020767d8();
extern s8 target_021cd8c4;
s32 gsXmlReadChildAsInt();
s32 strcmp();
void sakeiSoapCallback();

s32 main_0207682c_usa_m2c(M2C_UNK arg0, s32 *arg1) {
    s32 sp0;

    if (sakeiGetHeaderValueInt(arg0, &str_Sake_File_Result, &sp0) == 0) {
        return 0;
    }
    *arg1 = target_020767d8(sp0);
    return 1;
}

void sakeShutdown(void) {
    gsifree();
}

s32 sakeiCheckHttpResult(s32 arg0) {
    switch (arg0) {
    case 0:
        return 0;
    case 1:
        return 6;
    default:
        return 4;
    }
}

void sakeiFreeRequest(void) {
    gsifree();
}

s32 sakeiCheckSakeResult(M2C_UNK *arg0) {
    if (strcmp(arg0, &str_Success) == 0) {
        return 0;
    }
    if (strcmp(arg0, &str_SecretKeyInvalid) == 0) {
        return 1;
    }
    if (strcmp(arg0, &str_ServiceDisabled) == 0) {
        return 2;
    }
    if (strcmp(arg0, &str_DatabaseUnavailable) == 0) {
        return 7;
    }
    if (strcmp(arg0, &str_LoginTicketInvalid) == 0) {
        return 8;
    }
    if (strcmp(arg0, &str_LoginTicketExpired) == 0) {
        return 9;
    }
    if (strcmp(arg0, &str_TableNotFound) == 0) {
        return 0xA;
    }
    if (strcmp(arg0, &str_RecordNotFound) == 0) {
        return 0xB;
    }
    if (strcmp(arg0, &str_FieldNotFound) == 0) {
        return 0xC;
    }
    if (strcmp(arg0, &str_FieldTypeInvalid) == 0) {
        return 0xD;
    }
    if (strcmp(arg0, &str_NoPermission) == 0) {
        return 0xE;
    }
    if (strcmp(arg0, &str_RecordLimitReached) == 0) {
        return 0xF;
    }
    if (strcmp(arg0, &str_AlreadyRated) == 0) {
        return 0x10;
    }
    if (strcmp(arg0, &str_NotRateable) == 0) {
        return 0x11;
    }
    if (strcmp(arg0, &str_NotOwned) == 0) {
        return 0x12;
    }
    if (strcmp(arg0, &str_FilterInvalid) == 0) {
        return 0x13;
    }
    if (strcmp(arg0, &str_SortInvalid) == 0) {
        return 0x14;
    }
    if (strcmp(arg0, &str_TargetFilterInvalid) == 0) {
        return 0x15;
    }
    return 0x16;
}

void main_02076870_usa_m2c(M2C_UNK arg0, s32 *arg1) {
    sakeiGetHeaderValueInt(arg0, &str_Sake_File_Id, arg1);
}

void main_02076d98_usa_m2c(void *arg0) {
    if (target_021cd8c4 == 0) {
        OS_SNPrintf(&target_021cd8c4, 0x80, &str_http_s_sake_gs_nintendowifi_net_SakeStorageServe, M2C_FIELD(arg0, s32 *, 0) + 4);
    }
    target_02053858(&target_021cd8c4, M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s32 *, 8), M2C_FIELD(arg0, s32 *, 0x18), sakeiSoapCallback, arg0);
}

s32 main_02077284_usa_m2c(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    gsXmlWriteStringElement(M2C_FIELD(arg0, s32 *, 0x18), &target_020c7470, &str_tableid_020c7524, M2C_FIELD(temp_r4, void **, 0));
    sakeiFillSoapRequestFieldValues(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 main_020772c0_usa_m2c(void *arg0) {
    if (gsXmlReadChildAsInt(M2C_FIELD(arg0, s32 *, 0x1C), &str_recordid_020c752c, M2C_FIELD(arg0, s32 *, 0xC)) == 0) {
        return 5;
    }
    return 0;
}

void main_020772ec_usa_m2c(void *arg0) {
    target_02076df8(arg0, &target_020c738c);
}

