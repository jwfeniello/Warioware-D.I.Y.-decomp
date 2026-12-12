/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshCreationModeStatusDisplay ov012_021e7c8c_usa_field_method_members_raw
#define GetFreeObjectTileCount target_0203135c
#define CountUsedObjectSlots target_0203137c
#define IsUnlockedFlag3100 target_021e9e10
#define IsObjectSlotEnabled target_021e9e64
#define IsUnlockedFlagBa70 target_021e9ebc
#define IsUnlockedFlagE616 target_021e9f64
#define gEditLock target_021a2c24
#define HasBackgroundPixels target_02030914
#define IsObjectSlotUsed target_02030964
#define IsGameSongPatternUsed target_020309f4
#define IsObjectRuleSlotUsed target_02030a34
#define HasAnyMicrogameObject target_02030a98
#define CountObjectArtBlocks target_02031188
#define ClearTextFieldTerminator target_020315e4
#define IsGlobalMode2Or4_021e9de8 target_021e9de8
#define IsUnlockedFlagE615 target_021e9f10
#define IsSceneModeFlagSet_021e9fb8 target_021e9fb8
#define IsUnlockedFlagE618 target_021e9ffc
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define UpdateCreationModeWidgets target_021e9768
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 HasBackgroundPixels(void *);
s32 IsObjectSlotUsed(void *, s32);
s32 IsGameSongPatternUsed(void *, s32);
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 HasAnyMicrogameObject(void *);
s32 CountUsedObjectSlots(void *);
u16 CountObjectArtBlocks(void *, s32);
u16 GetFreeObjectTileCount(void *);
u8 *ClearTextFieldTerminator(void *);
s32 IsGlobalMode2Or4_021e9de8(u8 *);
s32 IsUnlockedFlag3100(u8 *);
s32 IsObjectSlotEnabled(u8 *, s32);
s32 IsUnlockedFlagBa70(u8 *);
s32 IsUnlockedFlagE615(u8 *);
s32 IsUnlockedFlagE616(u8 *);
s32 IsSceneModeFlagSet_021e9fb8(u8 *);
s32 IsUnlockedFlagE618(u8 *);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void UpdateCreationModeWidgets(u8 *);
extern s32 target_021a2bd4;
extern s32 gEditLock;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
extern u8 gSaveManagerHigh[];
extern void *target_021cb850;
}

#define SHOW(off, v) SetControlVisibility(self + (off), (v))
#define ANIM(off, v) SetEntryAnimation(self + (off), 0, (v))
#define SAVE (*(void **)(gSaveManagerHigh + 0xb2c))

extern "C" void RefreshCreationModeStatusDisplay(u8 *self)
{
    s32 v;

    SHOW(0x382c, 1);
    SHOW(0x3a74, 1);
    SHOW(0x3be4, 1);
    ANIM(0x3a74, gEditLock == 1 ? 2 : 0);
    ANIM(0x3e2c, gEditLock == 1 ? 2 : 0);
    switch (*(s16 *)(self + 0x296a)) {
    case 0:
        if (target_021a2ca8 == 0) {
            if (HasBackgroundPixels(SAVE) == 0 && IsUnlockedFlag3100(self) == 0)
                v = 1;
            else
                v = 0;
            SHOW(0x35e4, v);
            SHOW(0x399c, v == 0);
            SHOW(0x3d54, 0);
            ANIM(0x36bc, 0);
            ANIM(0x382c, 0);
            if (IsUnlockedFlag3100(self) != 0) {
                ANIM(0x3a74, 2);
                SHOW(0x3be4, 0);
            }
        } else {
            v = 0;
            void **sv = &target_021cb850;
            if (IsObjectSlotUsed(*sv, target_021a2ca8 - 1) == 0) {
                if (IsObjectSlotEnabled(self, target_021a2ca8 - 1) == 0)
                    v = 1;
            }
            SHOW(0x35e4, v);
            SHOW(0x399c, 0);
            SHOW(0x3d54, v == 0);
            SHOW(0x410c, 1);
            v = CountUsedObjectSlots(*sv) != 0xf;
            if (v)
                v = IsGlobalMode2Or4_021e9de8(self) == 0 ? 1 : 0;
            SHOW(0x3f9c, v);
            SHOW(0x427c, 1);
            ANIM(0x36bc, GetFreeObjectTileCount(*sv) != 0 ? 0 : 2);
            ANIM(0x382c, GetFreeObjectTileCount(*sv) != 0 ? 0 : 2);
            ANIM(0x410c, IsObjectRuleSlotUsed(*sv, target_021a2ca8 - 1, 0) != 0 ? 2 : 0);
            {
                void *save = *sv;
                u16 need = CountObjectArtBlocks(save, target_021a2ca8 - 1);
                int ok = need <= GetFreeObjectTileCount(save);
                ANIM(0x3f9c, ok ? 0 : 2);
            }
            if (IsObjectSlotEnabled(self, target_021a2ca8 - 1) != 0) {
                ANIM(0x3e2c, 2);
                SHOW(0x3f9c, 0);
                SHOW(0x410c, 0);
                SHOW(0x427c, 0);
            }
        }
        break;
    case 1:
        if (IsGameSongPatternUsed(SAVE, 0) == 0 && IsUnlockedFlagBa70(self) == 0)
            v = 1;
        else
            v = 0;
        SHOW(0x35e4, v);
        SHOW(0x399c, v == 0);
        SHOW(0x3d54, 0);
        ANIM(0x36bc, 0);
        ANIM(0x382c, 0);
        if (IsUnlockedFlagBa70(self) != 0) {
            ANIM(0x3a74, 2);
            SHOW(0x3be4, 0);
        }
        break;
    case 2:
        if (target_021a2ca4 == 0) {
            void **sv = &target_021cb850;
            v = HasAnyMicrogameObject(*sv) == 0;
            SHOW(0x35e4, v);
            SHOW(0x399c, v == 0);
            SHOW(0x3d54, 0);
            ANIM(0x36bc, target_021a2ca4 == 0 && CountUsedObjectSlots(*sv) == 0 ? 2 : 0);
            SHOW(0x382c, 0);
            if (IsUnlockedFlagE615(self) != 0) {
                ANIM(0x3a74, 2);
                SHOW(0x3be4, 0);
                SHOW(0x35e4, 0);
            }
        } else {
            if (*ClearTextFieldTerminator(SAVE) == 0 && IsUnlockedFlagE616(self) == 0)
                v = 1;
            else
                v = 0;
            SHOW(0x35e4, v);
            SHOW(0x399c, v == 0);
            SHOW(0x3d54, 0);
            ANIM(0x36bc, 0);
            SHOW(0x382c, 0);
            if (IsUnlockedFlagE616(self) != 0) {
                SHOW(0x3a74, 0);
                SHOW(0x3be4, 0);
            }
        }
        break;
    case 3:
        if (target_021a2bd4 == 0) {
            SHOW(0x35e4, 0);
            SHOW(0x399c, IsSceneModeFlagSet_021e9fb8(self) == 0);
            SHOW(0x3d54, 0);
            SHOW(0x3be4, 0);
        } else {
            SHOW(0x35e4, 0);
            SHOW(0x399c, IsUnlockedFlagE618(self) == 0);
            SHOW(0x3d54, 0);
            SHOW(0x3be4, 0);
        }
        break;
    }
    SHOW(0x43ec, 0);
    SHOW(0x47a4, 0);
    SHOW(0x63cc, 0);
    UpdateCreationModeWidgets(self);
}
