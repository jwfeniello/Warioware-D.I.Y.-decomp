/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRuleDescriptionMessage ov019_021f3ae0_usa_editor_text
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ReadSignedRuleBits target_0202d6f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK * GetMessageString();
extern M2C_UNK gMessageBank;
extern M2C_UNK target_0220f360;
s32 ReadRuleBits();
s32 ReadSignedRuleBits();
u32 ClampUnsigned_021e389c();

M2C_UNK * GetRuleDescriptionMessage(void *menu, void *arg1, void *arg2) {
    s32 temp_r0_7;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_8;
    u32 temp_r0_9;

    temp_r0 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 0, 4), 0, 7);
    switch (temp_r0) {
case 1: 
        temp_r0_2 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 4, 2), 0, 2);
        switch (temp_r0_2) {
        case 0:
            return GetMessageString(&gMessageBank, arg2 + 0x14019B);
        case 1:
            return GetMessageString(&gMessageBank, arg2 + 0x14019D);
        default:
            return GetMessageString(&gMessageBank, arg2 + 0x14019F);
        }
        break;
    case 2: 
        temp_r0_3 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 4, 8), 0, 2);
        switch (temp_r0_3) {
        case 0:
            if (ReadSignedRuleBits(arg1, 0xC, 8) != 0x41) {
                return GetMessageString(&gMessageBank, arg2 + 0x140192);
            }
            return GetMessageString(&gMessageBank, 0x140197);
        case 1:
            if (ReadSignedRuleBits(arg1, 0xC, 8) != 0x41) {
                return GetMessageString(&gMessageBank, arg2 + 0x140194);
            }
            return GetMessageString(&gMessageBank, 0x140198);
        default:
            return GetMessageString(&gMessageBank, 0x140196);
        }
        break;
    case 3: 
        temp_r0_4 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 4, 2), 0, 2);
        switch (temp_r0_4) {
        case 0:
            temp_r0_5 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 0x32, 2), 0, 2);
            switch (temp_r0_5) {
            case 0:
                return GetMessageString(&gMessageBank, arg2 + 0x140158);
            case 1:
                return GetMessageString(&gMessageBank, arg2 + 0x14015A);
            default:
                return GetMessageString(&gMessageBank, arg2 + 0x140158);
            }
            break;
        case 1:
            temp_r0_6 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 0x32, 2), 0, 2);
            switch (temp_r0_6) {
            case 0:
                return GetMessageString(&gMessageBank, arg2 + 0x14015C);
            case 1:
                return GetMessageString(&gMessageBank, arg2 + 0x14015E);
            default:
                return GetMessageString(&gMessageBank, arg2 + 0x14015C);
            }
            break;
        default:
            return GetMessageString(&gMessageBank, arg2 + 0x140160);
        }
        break;
    case 4: 
        temp_r0_7 = (s32) ClampUnsigned_021e389c(ReadRuleBits(arg1, 0xC, 4), 0, 0xF);
        if ((temp_r0_7 >= 0) && (temp_r0_7 < 0xF)) {
            temp_r0_8 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 0x10, 8), 0, 4);
            switch (temp_r0_8) {
            case 0:
                return GetMessageString(&gMessageBank, arg2 + 0x140182);
            case 1:
                return GetMessageString(&gMessageBank, arg2 + 0x140184);
            case 2:
                return GetMessageString(&gMessageBank, arg2 + 0x140186);
            case 3:
                return GetMessageString(&gMessageBank, arg2 + 0x140188);
            default:
                return &target_0220f360;
            }
        } else {
            return &target_0220f360;
        }
        break;
    case 5: 
        temp_r0_9 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 4, 8), 0, 2);
        switch (temp_r0_9) {
        case 0:
            return GetMessageString(&gMessageBank, arg2 + 0x140151);
        case 1:
            return GetMessageString(&gMessageBank, arg2 + 0x140154);
        default:
            return GetMessageString(&gMessageBank, arg2 + 0x140153);
        }
        break;
    case 6: 
        temp_r0_10 = ClampUnsigned_021e389c(ReadRuleBits(arg1, 4, 8), 0, 6);
        switch (temp_r0_10) {
case 0: 
            return GetMessageString(&gMessageBank, arg2 + 0x140167);
        case 1: 
            return GetMessageString(&gMessageBank, arg2 + 0x140169);
        case 2: 
            return GetMessageString(&gMessageBank, arg2 + 0x14016B);
        case 3: 
            return GetMessageString(&gMessageBank, arg2 + 0x14016D);
        case 4: 
            return GetMessageString(&gMessageBank, arg2 + 0x14016F);
        case 5: 
            return GetMessageString(&gMessageBank, arg2 + 0x140171);
        default: 
            return GetMessageString(&gMessageBank, 0x140173);
        }
        break;
    case 7: 
        return &target_0220f360;
    default: case 0: 
        return NULL;
    }
}
