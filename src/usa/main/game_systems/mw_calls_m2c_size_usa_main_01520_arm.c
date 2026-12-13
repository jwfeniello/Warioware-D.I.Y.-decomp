/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SumRecordFieldBAcrossObjects main_02031d24_usa_m2c
#define SumObjectAnimationBytesForGroup main_02031c24_usa_m2c
#define SumRecordFieldAAcrossObjects main_02031ca4_usa_m2c
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CountRuleConditions target_0202dde8
#define CountRuleActions target_0202de40
#define GetSavedArtFrameCount target_0202e664
#define GetObjectSize target_02030fec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

s32 CountRuleConditions();
s32 CountRuleActions();
s32 GetSavedArtFrameCount();
s32 IsObjectSlotUsed();
s32 IsObjectRuleSlotUsed();
s32 GetObjectSize();

s32 SumRecordFieldBAcrossObjects(s32 arg0) {
    s32 temp_r0;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r6 = 0;
    var_r7 = 0;
    do {
        if ((IsObjectSlotUsed(arg0, var_r7) != 0) && (IsObjectRuleSlotUsed(arg0, var_r7, 0) != 0)) {
            var_r8 = 1;
            do {
                temp_r0 = CountRuleActions((var_r8 * 0x78) + ((var_r7 * 0x2D0) + (arg0 + 0xBB89)));
                var_r8 += 1;
                var_r6 += temp_r0;
            } while (var_r8 < 6);
        }
        var_r7 += 1;
    } while (var_r7 < 0xF);
    return var_r6;
}

s32 SumObjectAnimationBytesForGroup(s32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r6 = 0;
    var_r7 = 0;
    do {
        if ((IsObjectSlotUsed(arg0, var_r7) != 0) && (arg1 == GetObjectSize(arg0, var_r7))) {
            var_r8 = 0;
            do {
                temp_r0 = GetSavedArtFrameCount(arg0 + 0xB104 + (var_r7 * 0x88), var_r8);
                var_r8 += 1;
                var_r6 += temp_r0;
            } while (var_r8 < 4);
        }
        var_r7 += 1;
    } while (var_r7 < 0xF);
    return var_r6;
}

s32 SumRecordFieldAAcrossObjects(s32 arg0) {
    s32 temp_r0;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r6 = 0;
    var_r7 = 0;
    do {
        if ((IsObjectSlotUsed(arg0, var_r7) != 0) && (IsObjectRuleSlotUsed(arg0, var_r7, 0) != 0)) {
            var_r8 = 1;
            do {
                temp_r0 = CountRuleConditions((var_r8 * 0x78) + ((var_r7 * 0x2D0) + (arg0 + 0xBB89)));
                var_r8 += 1;
                var_r6 += temp_r0;
            } while (var_r8 < 6);
        }
        var_r7 += 1;
    } while (var_r7 < 0xF);
    return var_r6;
}

