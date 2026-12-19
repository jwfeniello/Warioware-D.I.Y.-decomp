/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditedGameComplete ov019_02206b60_usa_CheckEditorObjectRecords_v0
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gEditLock;
extern u8 gSaveManagerHigh[];
int ReadRuleBits(u8 *, int, int), ClampUnsigned_021e389c(int, int, int);
}

extern "C" int IsEditedGameComplete() {
    u8 *model = *(u8 **)(gSaveManagerHigh + 0xb2c) + 0xbb89;
    if (model[0x2a90] == 1) {
        int any = 0;
        for (int i = 0; i < 6; i++)
            for (int j = 0; j < 6; j++)
                if (ReadRuleBits(model + 0x2a30 + i * 6 + j, 0, 4))
                    any = 1;
        if (!any)
            return 0;
    }
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 6; j++) {
            u8 *obj = model + i * 720 + j * 120;
            for (int k = 0; k < 6; k++)
                if (ClampUnsigned_021e389c(ReadRuleBits(obj + k * 8, 52, 2), 0, 2) == 1)
                    return 0;
            for (int k = 0; k < 6; k++)
                if (ClampUnsigned_021e389c(ReadRuleBits(obj + 48 + k * 12, 68, 2), 0, 2) == 1)
                    return 0;
        }
    }
    return 1;
}
