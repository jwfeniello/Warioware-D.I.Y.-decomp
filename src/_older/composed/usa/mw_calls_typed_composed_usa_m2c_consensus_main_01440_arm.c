/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameRuleEntries main_02030054_usa_m2c_consensus_composed
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CopyRuleEntries target_0202f5a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#define NULL 0

s32 IsObjectSlotUsed();
s32 IsObjectRuleSlotUsed();
void CopyRuleEntries();

s32 CopyMicrogameRuleEntries(s32 *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_ip;

    if (arg1 == NULL) {
        return 0;
    }
    if ((arg2 < 0) || (arg2 >= 0xF)) {
        return 0;
    }
    if ((arg3 < 0) || (arg3 >= 0xF)) {
        return 0;
    }
    if ((arg4 < 0) || (arg4 >= 6)) {
        return 0;
    }
    if (IsObjectSlotUsed((s32) arg0, arg2) == 0) {
        return 0;
    }
    if (IsObjectSlotUsed((s32) arg0, arg3) == 0) {
        return 0;
    }
    if (IsObjectRuleSlotUsed(arg1, arg2, arg4) == 0) {
        return 0;
    }
    CopyRuleEntries((arg3 * 0x2D0) + (s32) (((void *)arg0) + 0xBB89) + (arg4 * 0x78), (arg2 * 0x2D0) + (s32) (((void *)arg1) + 0xBB89) + (arg4 * 0x78));
    return 1;
}

