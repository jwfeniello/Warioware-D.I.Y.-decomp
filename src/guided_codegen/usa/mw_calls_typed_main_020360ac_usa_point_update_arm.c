/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideTransferIconsAndSetPos_148 main_020360ac_usa_point_update
#define DestructImageBuffer target_01ff81fc
#define ReleaseImageBuffer target_01ff8364
#define ConstructVirtualBaseWithVtt target_02002090
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define DestroySoundHandle target_02005b70
#define DestructImageBufferC target_02008c44
#define ReleaseTileBuffer target_02008dec
#define DestroyMemberAt20 target_0200cd04
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define LoadScriptTableAndCountEntries target_02034a4c
#define CopyRecord target_02034ca8
#define PopScriptCallStack target_0203502c
#define DestroySceneWidgetResources target_02035ad4
#define DestructTextLabel target_0204364c
#define DestroyTextControl target_02043798
#define DestroyWidgetPanelMembers target_02043f0c
#define ResetWidgetSubObjects target_02044530
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 DestructImageBuffer();
 ReleaseImageBuffer();
 ConstructVirtualBaseWithVtt();
 FreeHeapLocked();
 OperatorDelete_02002878();
 DestroySoundHandle();
 DestructImageBufferC();
 ReleaseTileBuffer();
 DestroyMemberAt20();
 DestructWidgetList_02011b80();
 DestructWidget_02012898();
 DestructWidgetList_02012908();
 LoadScriptTableAndCountEntries();
 CopyRecord();
 PopScriptCallStack();
 DestroySceneWidgetResources();
 DestructTextLabel();
 DestroyTextControl();
 DestroyWidgetPanelMembers();
 ResetWidgetSubObjects();
extern M2C_UNK target_020c1478;
extern M2C_UNK target_020c1628;
extern M2C_UNK target_020c1998;
extern M2C_UNK target_020c19f8;
extern M2C_UNK target_020c1a68;

void HideTransferIconsAndSetPos_148(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r1;

    VOL_FIELD(arg0, u8 *, 0x574) = (u8) (VOL_FIELD(arg0, u8 *, 0x574) | 0x80);
    VOL_FIELD(arg0, u8 *, 0x6E4) = (u8) (VOL_FIELD(arg0, u8 *, 0x6E4) | 0x80);
    VOL_FIELD(arg0, u8 *, 0x854) = (u8) (VOL_FIELD(arg0, u8 *, 0x854) | 0x80);
    VOL_FIELD(arg0, s32 *, 0x1A8) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_020c1478, s32 *, 0x148);
        point.y = VOL_FIELD(&target_020c1478, s32 *, 0x14C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1F8)) = point;
    }
}
