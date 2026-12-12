/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementRecordCounter33E0AndInit main_0202b318_usa_recovered_types
#define ResetSceneRecordSlots target_020308a0
#define ClearTrackEntryFlags target_02032028
#define DoNothing_020321e4 target_020321e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021a33e0;
extern M2C_UNK target_021cad24;
extern s32 ResetSceneRecordSlots();
extern s32 ClearTrackEntryFlags();
extern s32 DoNothing_020321e4(void *);

void IncrementRecordCounter33E0AndInit(s32 arg0, s32 arg1) {
    *(u32 *)((u8 *)&target_021a33e0 + ((arg1 * 4))) = *(u32 *)((u8 *)&target_021a33e0 + ((arg1 * 4))) + 1;
    switch (arg1) {
    case 0:
        ResetSceneRecordSlots(M2C_FIELD(&target_021cad24, void **, 0xB2C));
        return;
    case 1:
        ClearTrackEntryFlags(M2C_FIELD(&target_021cad24, void **, 0xB2C));
        return;
    case 2:
        DoNothing_020321e4(M2C_FIELD(&target_021cad24, void **, 0xB2C));
        return;
    }
}
