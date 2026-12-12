/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadByteValue target_020a6338
#define DGT_Hash1Reset target_0209986c
#define DGT_Hash1GetDigest_R target_02099974
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;

extern void target_020a61c0(void *table, int polynomial);
extern u8 ReadByteValue(void *table, void *data, int size);
extern void DGT_Hash1Reset(void *context);
extern void target_020998ac(void *context, void *data, int size);
extern void DGT_Hash1GetDigest_R(void *digest, void *context);

u64 ov030_02245000_usa_DWC_Acc_CreateFriendKey(int profile, unsigned game, int method)
{
    unsigned table[64], context[22];
    unsigned char digest[16];
    unsigned code[2];
    unsigned checksum;

    code[0] = profile;
    code[1] = game;
    switch (method) {
    case 0:
        target_020a61c0(table, 7);
        checksum = ReadByteValue(table, code, sizeof(code)) & 0x7f;
        break;
    case 1:
    default:
        DGT_Hash1Reset(context);
        target_020998ac(context, code, sizeof(code));
        DGT_Hash1GetDigest_R(digest, context);
        checksum = (digest[0] >> 1) & 0x7f;
        break;
    }
    return ((u64)checksum << 32) | (unsigned)profile;
}
