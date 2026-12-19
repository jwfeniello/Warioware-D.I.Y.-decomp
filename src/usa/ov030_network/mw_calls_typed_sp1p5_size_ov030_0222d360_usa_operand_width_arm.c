/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_dispFocus ov030_0222d360_usa_operand_width
#define keyboard10_dispFocus_data_0224e94e target_0224e94e
#define keyboard10_dispFocus_data_0224e950 target_0224e950
#define DWCi_CELLlGetObj target_02242408
#define DWCi_CELLlSetPosition target_02242540
#define DWCi_CEINlSet target_02242718
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK keyboard10_dispFocus_data_0224e94e;
extern M2C_UNK keyboard10_dispFocus_data_0224e950;
extern s32 DWCi_CELLlGetObj();
extern s32 DWCi_CELLlSetPosition();
extern s32 target_02242630();
extern s32 DWCi_CEINlSet();
extern void *target_022556c0;

void keyboard10_dispFocus(void) {
    s32 temp_ip;
    s32 var_r4;

    if ((s32) M2C_FIELD(target_022556c0, s8 *, 0x63) <= 0xB) {
        var_r4 = 0x44;
    } else {
        var_r4 = 0x45;
    }
    DWCi_CEINlSet(0, var_r4, (void *) DWCi_CELLlGetObj(M2C_FIELD(target_022556c0, u32 *, 0x58), 0U));
    target_02242630((void *) M2C_FIELD(target_022556c0, u32 *, 0x58), -1, 2);
    temp_ip = M2C_FIELD(target_022556c0, s8 *, 0x63) * 4;
    DWCi_CELLlSetPosition((void *) M2C_FIELD(target_022556c0, u32 *, 0x58), -1, (s32) *(u16 *)((u8 *)&keyboard10_dispFocus_data_0224e94e + temp_ip), (s32) *(u16 *)((u8 *)&keyboard10_dispFocus_data_0224e950 + temp_ip));
}
