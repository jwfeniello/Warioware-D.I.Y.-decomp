/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSceneActionButton ov004_021e6d08_usa_point_update
#define gSaveManagerHigh target_021cad24
#define ShowControlWithParams target_02012198
#define OpenRecordEntry target_0202bff0
#define ActivateButtonAndPlaySound target_02037bd4
#define OpenSceneActionPrompt_021e6848 target_021e6848
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021b5d24;
extern M2C_UNK gSaveManagerHigh;
extern M2C_UNK target_021eb480;
extern s32 ShowControlWithParams();
extern s32 OpenRecordEntry();
extern s32 ActivateButtonAndPlaySound();
extern s32 OpenSceneActionPrompt_021e6848();
extern s32 GetSceneSelectionIndex_021ea560();
extern u32 gSaveManager;
extern u8 target_021a2b5d;

void HandleSceneActionButton(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;
    s32 temp_r1;
    u8 temp_r5;

    temp_r5 = target_021a2b5d;
    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    temp_r0 = (s32) GetSceneSelectionIndex_021ea560(arg0, temp_r5);
    VOL_FIELD(&gSaveManagerHigh, s32 *, 0xB48) = temp_r0;
    outgoing_0 = temp_r0;
    OpenRecordEntry(&gSaveManager, (s32) &target_021b5d24, 0, 6, outgoing_0);
    if (VOL_FIELD(&gSaveManagerHigh, u8 *, 0xB08) != 0) {
        OpenSceneActionPrompt_021e6848(arg0);
        return;
    }
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x239E0), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021eb480, s32 *, 0x210);
        point.y = VOL_FIELD(&target_021eb480, s32 *, 0x214) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
    }
}
