#include "wwdiy/dwc_move.h"

/* The friend key of a profile: its ID, and above that a 7-bit checksum of ID
 * and game code: a CRC-8 (method 0) or the start of an MD5 hash. */
u64 DWC_Acc_CreateFriendKey(u32 profileId, u32 gameCode, int method)
{
    u32 table[64], context[22];
    u8 digest[16];
    u32 code[2];
    u32 checksum;

    code[0] = profileId;
    code[1] = gameCode;
    switch (method) {
    case 0:
        MATHi_CRC8InitTable(table, 7);
        checksum = MATH_CalcCRC8(table, code, sizeof(code)) & 0x7f;
        break;
    case 1:
    default:
        DGT_Hash1Reset(context);
        MATH_MD5Update(context, code, sizeof(code));
        DGT_Hash1GetDigest_R(digest, context);
        checksum = (digest[0] >> 1) & 0x7f;
        break;
    }
    return ((u64)checksum << 32) | profileId;
}
