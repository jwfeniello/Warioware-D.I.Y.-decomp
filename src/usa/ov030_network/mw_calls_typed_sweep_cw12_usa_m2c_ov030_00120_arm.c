/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Add_HeaderItem target_02211ae8
#define OS_SNPrintf target_02092cfc
#define str_Connection_0224f4e8 target_0224f4e8
#define str_close_ov030 target_0224f4f4
#define str_Content_Length_0224f508 target_0224f508
#define strstr target_020ab7b4
#define Strlen_020ab40c target_020ab40c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OS_SNPrintf();
extern s8 str_Connection_0224f4e8;
extern s8 str_close_ov030;
extern s8 target_0224f4fc;
extern s8 target_0224f504;
extern s8 str_Content_Length_0224f508;
s32 DWC_Http_Add_HeaderItem();
s8 * strstr();
u32 Strlen_020ab40c();

s32 ov030_022112dc_usa_m2c_sweep_cw12_natural(s8 *arg0) {
    s8 sp0;
    u32 temp_r0;

    if (DWC_Http_Add_HeaderItem(arg0, &str_Connection_0224f4e8, &str_close_ov030) != 0) {
        return 1;
    }
    temp_r0 = Strlen_020ab40c(strstr(M2C_FIELD(arg0, s8 **, 0x19F8), &target_0224f4fc) + 4);
    if (temp_r0 != 0) {
        OS_SNPrintf(&sp0, 7, &target_0224f504, temp_r0);
        if (DWC_Http_Add_HeaderItem(arg0, &str_Content_Length_0224f508, &sp0) != 0) {
            return 1;
        }
    }
    return 0;
}

