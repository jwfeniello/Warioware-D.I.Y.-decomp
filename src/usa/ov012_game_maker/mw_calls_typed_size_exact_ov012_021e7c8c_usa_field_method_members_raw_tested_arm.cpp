/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMakerPartButtons ov012_021e7c8c_usa_field_method_members_raw
#define GetFreeObjectTileCount target_0203135c
#define CountUsedObjectSlots target_0203137c
#define IsMakerBackgroundLocked target_021e9e10
#define IsMakerObjectLocked target_021e9e64
#define IsMakerSongLocked target_021e9ebc
#define IsMakerCommandLocked target_021e9f64
#define ApplyMakerReadOnly target_021e9768
#define gEditLock target_021a2c24
#define HasBackgroundPixels target_02030914
#define IsObjectSlotUsed target_02030964
#define IsGameSongPatternUsed target_020309f4
#define IsObjectRuleSlotUsed target_02030a34
#define HasAnyMicrogameObject target_02030a98
#define CountObjectArtBlocks target_02031188
#define ClearTextFieldTerminator target_020315e4
#define IsMakerEditLock2Or4 target_021e9de8
#define IsMakerRulesLocked target_021e9f10
#define IsMakerTitleLocked target_021e9fb8
#define IsMakerLengthLocked target_021e9ffc
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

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
s32 IsMakerEditLock2Or4(MicrogameMaker *);
s32 IsMakerBackgroundLocked(MicrogameMaker *);
s32 IsMakerObjectLocked(MicrogameMaker *, s32);
s32 IsMakerSongLocked(MicrogameMaker *);
s32 IsMakerRulesLocked(MicrogameMaker *);
s32 IsMakerCommandLocked(MicrogameMaker *);
s32 IsMakerTitleLocked(MicrogameMaker *);
s32 IsMakerLengthLocked(MicrogameMaker *);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void ApplyMakerReadOnly(MicrogameMaker *);
extern s32 gMakerInfoItem;
extern s32 gEditLock;
extern s32 gMakerAssemblyItem;
extern s32 gMakerArtItem;
extern u8 gSaveManagerHigh[];
extern void *MAKER_GAME_SYMBOL;
}

#define SHOW(control, visible) SetControlVisibility(&self->control, (visible))
#define ANIM(button, animation) SetEntryAnimation(&self->button, 0, (animation))
#define SAVE (*(void **)(gSaveManagerHigh + MAKER_GAME_OFFSET))

/* Shows the buttons for the part shown: the new part panel (make,
 * import) for a part not made yet, the part panel (edit, delete) or for
 * an object the object panel (edit, copy, delete, name). A locked part
 * (the Is*Locked functions) keeps only its edit button, showing the view
 * animation; read only, every edit button shows it. The make and import
 * buttons are greyed out without free capacity, delete for an object with
 * AI, copy when the object does not fit; there is no copy with 15 objects
 * or under edit lock 2 or 4. The AI needs an object to be made. Hides the
 * copy and import panels and applies the read-only rules
 * (ApplyMakerReadOnly). */
extern "C" void RefreshMakerPartButtons(MicrogameMaker *self)
{
    s32 v;

    SHOW(newPartButtons[PART_BUTTON_IMPORT], 1);
    SHOW(partButtons[PART_BUTTON_EDIT], 1);
    SHOW(partButtons[PART_BUTTON_DELETE], 1);
    ANIM(partButtons[PART_BUTTON_EDIT], gEditLock == MAKER_EDIT_READ_ONLY ? MAKER_BUTTON_VIEW : 0);
    ANIM(objectButtons[PART_BUTTON_EDIT], gEditLock == MAKER_EDIT_READ_ONLY ? MAKER_BUTTON_VIEW : 0);
    switch (self->tabGroup.selected) {
    case MAKER_TAB_ART:
        if (gMakerArtItem == MAKER_ART_BACKGROUND) {
            if (HasBackgroundPixels(SAVE) == 0 && IsMakerBackgroundLocked(self) == 0)
                v = 1;
            else
                v = 0;
            SHOW(newPartPanel, v);
            SHOW(partPanel, v == 0);
            SHOW(objectPanel, 0);
            ANIM(newPartButtons[PART_BUTTON_EDIT], 0);
            ANIM(newPartButtons[PART_BUTTON_IMPORT], 0);
            if (IsMakerBackgroundLocked(self) != 0) {
                ANIM(partButtons[PART_BUTTON_EDIT], MAKER_BUTTON_VIEW);
                SHOW(partButtons[PART_BUTTON_DELETE], 0);
            }
        } else {
            v = 0;
            void **game = &MAKER_GAME_SYMBOL;
            if (IsObjectSlotUsed(*game, gMakerArtItem - 1) == 0) {
                if (IsMakerObjectLocked(self, gMakerArtItem - 1) == 0)
                    v = 1;
            }
            SHOW(newPartPanel, v);
            SHOW(partPanel, 0);
            SHOW(objectPanel, v == 0);
            SHOW(objectButtons[OBJECT_BUTTON_DELETE], 1);
            v = CountUsedObjectSlots(*game) != MAKER_OBJECTS;
            if (v)
                v = IsMakerEditLock2Or4(self) == 0 ? 1 : 0;
            SHOW(objectButtons[OBJECT_BUTTON_COPY], v);
            SHOW(objectButtons[OBJECT_BUTTON_NAME], 1);
            ANIM(newPartButtons[PART_BUTTON_EDIT], GetFreeObjectTileCount(*game) != 0 ? 0 : MAKER_BUTTON_VIEW);
            ANIM(newPartButtons[PART_BUTTON_IMPORT], GetFreeObjectTileCount(*game) != 0 ? 0 : MAKER_BUTTON_VIEW);
            ANIM(objectButtons[OBJECT_BUTTON_DELETE], IsObjectRuleSlotUsed(*game, gMakerArtItem - 1, 0) != 0 ? MAKER_BUTTON_VIEW : 0);
            {
                void *save = *game;
                u16 need = CountObjectArtBlocks(save, gMakerArtItem - 1);
                int ok = need <= GetFreeObjectTileCount(save);
                ANIM(objectButtons[OBJECT_BUTTON_COPY], ok ? 0 : MAKER_BUTTON_VIEW);
            }
            if (IsMakerObjectLocked(self, gMakerArtItem - 1) != 0) {
                ANIM(objectButtons[PART_BUTTON_EDIT], MAKER_BUTTON_VIEW);
                SHOW(objectButtons[OBJECT_BUTTON_COPY], 0);
                SHOW(objectButtons[OBJECT_BUTTON_DELETE], 0);
                SHOW(objectButtons[OBJECT_BUTTON_NAME], 0);
            }
        }
        break;
    case MAKER_TAB_MUSIC:
        if (IsGameSongPatternUsed(SAVE, 0) == 0 && IsMakerSongLocked(self) == 0)
            v = 1;
        else
            v = 0;
        SHOW(newPartPanel, v);
        SHOW(partPanel, v == 0);
        SHOW(objectPanel, 0);
        ANIM(newPartButtons[PART_BUTTON_EDIT], 0);
        ANIM(newPartButtons[PART_BUTTON_IMPORT], 0);
        if (IsMakerSongLocked(self) != 0) {
            ANIM(partButtons[PART_BUTTON_EDIT], MAKER_BUTTON_VIEW);
            SHOW(partButtons[PART_BUTTON_DELETE], 0);
        }
        break;
    case MAKER_TAB_ASSEMBLY:
        if (gMakerAssemblyItem == 0) {
            void **game = &MAKER_GAME_SYMBOL;
            v = HasAnyMicrogameObject(*game) == 0;
            SHOW(newPartPanel, v);
            SHOW(partPanel, v == 0);
            SHOW(objectPanel, 0);
            ANIM(newPartButtons[PART_BUTTON_EDIT], gMakerAssemblyItem == 0 && CountUsedObjectSlots(*game) == 0 ? MAKER_BUTTON_VIEW : 0);
            SHOW(newPartButtons[PART_BUTTON_IMPORT], 0);
            if (IsMakerRulesLocked(self) != 0) {
                ANIM(partButtons[PART_BUTTON_EDIT], MAKER_BUTTON_VIEW);
                SHOW(partButtons[PART_BUTTON_DELETE], 0);
                SHOW(newPartPanel, 0);
            }
        } else {
            if (*ClearTextFieldTerminator(SAVE) == 0 && IsMakerCommandLocked(self) == 0)
                v = 1;
            else
                v = 0;
            SHOW(newPartPanel, v);
            SHOW(partPanel, v == 0);
            SHOW(objectPanel, 0);
            ANIM(newPartButtons[PART_BUTTON_EDIT], 0);
            SHOW(newPartButtons[PART_BUTTON_IMPORT], 0);
            if (IsMakerCommandLocked(self) != 0) {
                SHOW(partButtons[PART_BUTTON_EDIT], 0);
                SHOW(partButtons[PART_BUTTON_DELETE], 0);
            }
        }
        break;
    case MAKER_TAB_INFO:
        if (gMakerInfoItem == MAKER_INFO_TITLE) {
            SHOW(newPartPanel, 0);
            SHOW(partPanel, IsMakerTitleLocked(self) == 0);
            SHOW(objectPanel, 0);
            SHOW(partButtons[PART_BUTTON_DELETE], 0);
        } else {
            SHOW(newPartPanel, 0);
            SHOW(partPanel, IsMakerLengthLocked(self) == 0);
            SHOW(objectPanel, 0);
            SHOW(partButtons[PART_BUTTON_DELETE], 0);
        }
        break;
    }
    SHOW(copyPanel, 0);
    SHOW(importList, 0);
    SHOW(importAnimationList, 0);
    ApplyMakerReadOnly(self);
}
