/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiPostGetContentType main_0205a75c_usa_m2c_stackargs_sweep_sp2p4_natural
#define ghiDoLookupPending main_0205bfe0_usa_m2c_stackargs_sweep_sp2p4_natural
#define ghiDoWaiting main_0205c7e8_usa_m2c_stackargs_sweep_sp2p4_natural
#define ghiCallProgressCallback target_020574bc
#define str_empty_020c4500 target_020c4500
#define str_application_dime target_020c4504
#define str_multipart_form_data_boundary_Qr4G823s23d_7d118e0 target_020c4518
#define str_text_xml target_020c455c
#define str_application_x_www_form_urlencoded target_020c4568
#define GOAGetLastError target_020501f4
#define GSISocketSelect target_02050204
#define gsiGetResolvedIP target_020505d0
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern u8 str_empty_020c4500;
extern u8 str_application_dime;
extern u8 str_multipart_form_data_boundary_Qr4G823s23d_7d118e0;
extern u8 str_text_xml;
extern u8 str_application_x_www_form_urlencoded;
s32 GOAGetLastError(s32);
s32 GSISocketSelect(s32, s32 *, s32 *, s32 *);
s32 gsiGetResolvedIP(void *);
void ghiCallProgressCallback(void *, u8 *, u8 *);

u8 * ghiPostGetContentType(void *arg0) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(arg0, void **, 0x160);
    if (temp_r1 == NULL) {
        return &str_empty_020c4500;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0x14) != 0) {
        return &str_application_dime;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0xC) != 0) {
        return &str_multipart_form_data_boundary_Qr4G823s23d_7d118e0;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0x10) != 0) {
        return &str_text_xml;
    }
    return &str_application_x_www_form_urlencoded;
}

void ghiDoLookupPending(void *arg0) {
    s32 temp_r0;

    temp_r0 = gsiGetResolvedIP(M2C_FIELD(arg0, void **, 0x1B0));
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_r0;
    if (temp_r0 == -1) {
        M2C_FIELD(arg0, void **, 0x1B0) = NULL;
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 4;
        return;
    }
    if (temp_r0 == 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 2;
        ghiCallProgressCallback(arg0, NULL, NULL);
        return;
    }
    M2C_FIELD(arg0, void **, 0x1B0) = NULL;
    M2C_FIELD(arg0, s32 *, 0x10) = 3;
    ghiCallProgressCallback(arg0, NULL, NULL);
}

void ghiDoWaiting(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = GSISocketSelect(M2C_FIELD(arg0, s32 *, 0x4C), &sp4, NULL, &sp0);
    if ((temp_r0 == -1) || ((temp_r0 == 1) && (sp0 != 0))) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 5;
        if (temp_r0 != -1) {
            var_r0 = 0;
        } else {
            var_r0 = GOAGetLastError(M2C_FIELD(arg0, s32 *, 0x4C));
        }
        M2C_FIELD(arg0, s32 *, 0x50) = var_r0;
        return;
    }
    if (temp_r0 != 1) {
        return;
    }
    if (sp4 == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 8;
    ghiCallProgressCallback(arg0, NULL, NULL);
}

