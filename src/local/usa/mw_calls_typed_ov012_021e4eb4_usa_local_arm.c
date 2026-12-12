/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuSlotCountDisplay ov012_021e4eb4_usa_local
#define PlaySoundEffect target_02005ba4
#define SetAnimationActive target_0200ee2c
#define UpdateObjectCapacityAnimation target_021e94fc
#define UpdateSlotCountDigits target_021e95a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_ov012_021e4eb4_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov012_021e95a0_arg0 {
    u8 padding_0[24264];
    u8 field_5ec8;
};
extern s32 target_021a2c98;
void PlaySoundEffect(void *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void target_021e896c(void *, s32, s32);
void UpdateObjectCapacityAnimation(void *);
void UpdateSlotCountDigits(struct Data_func_ov012_021e95a0_arg0 *, s32);

void UpdateMenuSlotCountDisplay(void *arg0, struct Data_func_ov012_021e4eb4_arg1 *arg1) {
    s32 var_r1;
    u32 var_r5;
    u8 temp_r4;

    temp_r4 = arg1->field_bc;
    if (M2C_FIELD((arg0 + temp_r4), u8 *, 0x1E828) == 0) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    if (var_r5 != 0) {
        var_r1 = 0xF1;
    } else {
        var_r1 = 0xF2;
    }
    PlaySoundEffect(arg0 + 0x285C, var_r1);
    M2C_FIELD((arg0 + arg1->field_bc), s8 *, 0x1E828) = var_r5;
    UpdateSlotCountDigits((struct Data_func_ov012_021e95a0_arg0 *) arg0, (s32) temp_r4);
    UpdateObjectCapacityAnimation(arg0);
    target_021e896c(arg0, target_021a2c98, 1);
    SetAnimationActive(arg0 + 0xD05C, 0);
}

