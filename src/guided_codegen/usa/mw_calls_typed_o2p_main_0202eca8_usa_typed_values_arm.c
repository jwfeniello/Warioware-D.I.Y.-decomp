/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountUsedEditorObjectSlots main_0202eca8_usa_typed_values
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_CountUsedEditorObjectSlots_arg0 {
    u8 padding_0[58870];
    u8 field_e5f6;
};

s32 IsObjectSlotUsed(s32, s32);
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 CountActiveMicrogameObjects(s32);
void MemCopyAsm(u16 *, u32, u32);

s32 CountUsedEditorObjectSlots(struct Data_CountUsedEditorObjectSlots_arg0 *arg0, s32 arg1, s32 arg2, u16 *arg3) {
    s32 var_r3;
    u8 *temp_r2;

    if ((arg1 < 0) || (arg1 >= 0xF)) {
        return 0;
    }
    if (IsObjectSlotUsed((s32) arg0, arg1) == 0) {
        return 0;
    }
    if ((arg2 == 0) && (IsObjectRuleSlotUsed(arg0, arg1, 0) == 0)) {
        var_r3 = CountActiveMicrogameObjects((s32) arg0) - 1;
        while (var_r3 >= 0) {
            temp_r2 = &arg0->padding_0[var_r3];
            M2C_FIELD((((void *)temp_r2) + 0xE5F6), s8 *, 1) = (s8) M2C_FIELD(temp_r2, s8 *, 0xE5F6);
            var_r3 -= 1;
        }
        arg0->field_e5f6 = (u8) arg1;
    }
    MemCopyAsm(arg3, (arg2 * 0x78) + ((arg1 * 0x2D0) + (s32) (&arg0->padding_0[0x89] + 0xBB00)), 0x78U);
    return 1;
}
