/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferModeComplete ov005_021e75dc_usa_m2c_callsite_size_composed
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define NormalizeTransferMode target_0220247c_a2
#define LoadSaveRecordFromArchive target_0202bef8
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
extern s32 gSaveManager;
extern s32 gSaveWorkBuffer;
s32  NormalizeTransferMode();
s32 LoadSaveRecordFromArchive();
s32 CheckTransferSecondaryDoneAndFlag();

void CheckTransferModeComplete(void *arg0) {
    s32 outgoing_4;
    s32 outgoing_0;
    s32 temp_r2;
    s32 temp_r5;

    if ((CheckTransferSecondaryDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C) == 3)) {
        M2C_FIELD(arg0, s8 *, 0x2551) = 0;
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x25C0);
        temp_r2 = NormalizeTransferMode(M2C_FIELD(arg0, s32 *, 0x25B8), (s32) (arg0 + 0x2000));
        outgoing_0 = temp_r5;
        outgoing_4 = &gSaveManager;
        if (LoadSaveRecordFromArchive(&gSaveManager, &gSaveWorkBuffer, temp_r2, 0U, outgoing_0, outgoing_4) == 0) {
            {
                struct Init_13 { u8 pad_0[9553]; s8 field_2551; u8 pad_2552[158010]; s8 field_28e8c; };
                struct Init_13 *state = (struct Init_13 *)arg0;
                state->field_2551 = 1;
                state->field_28e8c = 1;
            }
            return;
        }
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xf60);
    }
}

