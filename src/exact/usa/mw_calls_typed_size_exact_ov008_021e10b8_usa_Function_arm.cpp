/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerSlotEditOrNew ov008_021e10b8_usa_Function
#define gSaveManager target_021a2d24
#define gBackupDevice target_0219f920
#define ActivateButtonAndPlaySound target_02037bd4
#define FreeSaveDataBuffer target_0202b2c0
#define CallIfEnabled target_020075e0
#define SetAnimationActive target_0200ee2c
#define CopyFromSaveSubBuffer target_0202b244
#define ShowControlWithParams target_02012198
#define MemCopyAsm target_020956d8
#define AllocAndLoadSceneBuffer target_0202b26c
#define gSaveWriteRecord target_021cb850
#define gSaveBrand target_021a2d4c
#define gEditLock target_021a2c24
#define gMessageBank target_021a2760
#define IsValidArchiveHeader target_0202da58
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define InitMicrogameArchive target_0202e96c
#define InitBlankRecord target_02031ebc
#define InitBlankRecordType1 target_02031f18
#define ClearBuffer3800_020320d0 target_020320d0
#define InitBlankRecordType2 target_020320e8
#define RestartControlAnimation target_0200f274
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define GetMessageString target_0200c3cc
#define SetModeIfChanged target_020176c4
/* NAMES END */
#pragma always_inline on
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

extern "C" {
/* SaveManager.pairSlot (wwdiy/save.h, gSaveManager + 0x28B30): per kind,
 * the slot being made. */
extern s32 target_021cb854[];
extern u8 gSaveManager[];
/* gSaveManager.workBuffers[1]: the creation given to the makers. */
struct MakerMaticWorkBuffer { u8 x[0x100]; };
extern MakerMaticWorkBuffer target_021b5d24;
/* SaveManagerHigh.writeRecord (gSaveManager + 0x28B2C). */
extern u8 *gSaveWriteRecord;
/* SaveRecord.brand and playerName (gSaveManager + 0x28 and + 0x3B):
 * copied into a new creation's text35 and text48 (RecordFile of
 * wwdiy/record_player.h: probably the brand and the creator's name). */
extern u8 gSaveBrand[];
extern u8 target_021a2d5f[];
extern s32 gEditLock;
extern u8 gBackupDevice[];
extern u8 target_021b5e14[];        /* workBuffers[1] + 0xF0: CreationHeader.deviceId */
extern u8 gMessageBank[];
extern u8 target_021c3d24[];        /* gMakerMaticGameE000 */
void CopyFromSaveSubBuffer(u8 *, u8 *, s32);
s32 IsValidArchiveHeader(u8 *);
void ActivateButtonAndPlaySound(MakerMatic *, MakerMaticSprite *, s32, s32, s32);
void ShowControlWithParams(SceneFade *, s32, s32, s32, s32);
void MemCopyAsm(u8 *, u8 *, s32);
void FreeSaveDataBuffer(u8 *);
void AllocAndLoadSceneBuffer(u8 *, u8 *, s32);
void ClearAndInitRecord_0202e7c0(u8 *);
void InitMicrogameArchive(u8 *, u8 *, u16, s32);
void InitBlankRecord(u8 *);
void InitBlankRecordType1(u8 *, u8 *, u16, s32);
void ClearBuffer3800_020320d0(u8 *);
void InitBlankRecordType2(u8 *, u8 *, u16, s32);
void CallIfEnabled(u8 *, u8 *);
void RestartControlAnimation(SceneList *, s32);
void SetAnimationActive(MakerMaticSprite *, s32);
void SetControlVisibility(MakerMaticSprite *, s32);
void CloseControlIfOpen(MakerMaticSprite *);
u8 *GetMessageString(u8 *, s32);
void SetModeIfChanged(u8 *, u8 *);
}

/* SaveRecord fields (wwdiy/save.h) a new creation records as its author. */
#define SAVE_OWNER_MAC 0x56
#define SAVE_CREATED_DAY 0x54
#define SAVE_SAVE_ID 0x50
/* CreationHeader (wwdiy/save.h) bytes cleared before a creation is edited:
 * unknownA5 and the u16 at 0xD8. */
#define HEADER_A5 0xa5
#define HEADER_D8 0xd8
/* RecordFile.text35 and text48 (wwdiy/record_player.h), 19 bytes each with
 * the last cleared first. */
#define HEADER_TEXT35 0x35
#define HEADER_TEXT48 0x48
#define HEADER_TEXT_LENGTH 0x13
#define MAKERMATIC_NEW_FRAMES 8

/* A new creation of each kind, made by this save. */
static inline void NewGame(u8 *buffer, u8 *save)
{
    ClearAndInitRecord_0202e7c0(buffer);
    InitMicrogameArchive(buffer, save + SAVE_OWNER_MAC, *(u16 *)(save + SAVE_CREATED_DAY), *(s32 *)(save + SAVE_SAVE_ID));
}
static inline void NewRecord(u8 *buffer, u8 *save)
{
    InitBlankRecord(buffer);
    InitBlankRecordType1(buffer, save + SAVE_OWNER_MAC, *(u16 *)(save + SAVE_CREATED_DAY), *(s32 *)(save + SAVE_SAVE_ID));
}
static inline void NewComic(u8 *buffer, u8 *save)
{
    ClearBuffer3800_020320d0(buffer);
    InitBlankRecordType2(buffer, save + SAVE_OWNER_MAC, *(u16 *)(save + SAVE_CREATED_DAY), *(s32 *)(save + SAVE_SAVE_ID));
}

/* Press handler of the edit and new buttons, and of OK on the length
 * screen. On the slot screen: the chosen slot's creation is copied to the
 * save manager (CopyFromSaveSubBuffer) and to workBuffers[1]. A filled slot
 * fades out into the kind's maker, with the save's names copied into the
 * creation. An empty slot gets a new creation of the kind and, after 8
 * frames, the name entry (MAKERMATIC_CB_OPEN_NAME_ENTRY), with the label
 * "new" and the bottom buttons switched over. On the length screen: the
 * chosen length is written into the game and the screen fades out into
 * the game maker. */
extern "C" void PressMakerSlotEditOrNew(MakerMatic *scene, MakerMaticSprite *button)
{
    if (!MENU_CONTROL_BITS(&scene->lengthList)->visible) {
        target_021cb854[gMakerMaticKind] = gMakerMaticSlot;
        CopyFromSaveSubBuffer(gSaveManager, scene->slotData[gMakerMaticSlot], gMakerMaticKind);
        if (IsValidArchiveHeader(scene->slotData[gMakerMaticSlot]) != 0) {
            ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
            ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, 0x10, 1, 1);
            u8 *work = (u8 *)&target_021b5d24;
            work[HEADER_A5] = 0;
            *(s16 *)(work + HEADER_D8) = 0;
            switch (gMakerMaticKind) {
            case MAKERMATIC_KIND_GAME: MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_OPEN_GAME_MAKER); break;
            case MAKERMATIC_KIND_RECORD: MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_OPEN_RECORD_MAKER_B); break;
            case MAKERMATIC_KIND_COMIC: MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_OPEN_COMIC_MAKER_B); break;
            }
            /* writeRecord is read again after each copy (a volatile pointer
             * in this source). */
            u8 *volatile *writeRecord = &gSaveWriteRecord;
            u8 *creation = *writeRecord;
            creation[HEADER_TEXT35 + HEADER_TEXT_LENGTH - 1] = 0;
            MemCopyAsm(gSaveBrand, creation + HEADER_TEXT35, HEADER_TEXT_LENGTH);
            creation = *writeRecord;
            creation[HEADER_TEXT48 + HEADER_TEXT_LENGTH - 1] = 0;
            MemCopyAsm(target_021a2d5f, creation + HEADER_TEXT48, HEADER_TEXT_LENGTH);
            FreeSaveDataBuffer(gSaveManager);
            AllocAndLoadSceneBuffer(gSaveManager, work, gMakerMaticKind);
            gEditLock = 0;
            return;
        }
        ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
        FreeSaveDataBuffer(gSaveManager);
        u8 *save = gSaveManager;
        u8 *work;
        switch (gMakerMaticKind) {
        case MAKERMATIC_KIND_GAME:
            work = (u8 *)&target_021b5d24;
            NewGame(work, save);
            CallIfEnabled(gBackupDevice, target_021b5e14);
            break;
        case MAKERMATIC_KIND_RECORD:
            work = (u8 *)&target_021b5d24;
            NewRecord(work, save);
            CallIfEnabled(gBackupDevice, target_021b5e14);
            break;
        case MAKERMATIC_KIND_COMIC:
            work = (u8 *)&target_021b5d24;
            NewComic(work, save);
            CallIfEnabled(gBackupDevice, target_021b5e14);
            break;
        }
        scene->base.control.flags |= SCENE_CONTROL_LOCKED;
        RestartControlAnimation(&scene->base.control, MAKERMATIC_NEW_FRAMES);
        MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_OPEN_NAME_ENTRY);
        MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
        gMakerMaticLabel = MAKERMATIC_LABEL_NEW;
        SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 0);
        SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL], 1);
        CloseControlIfOpen(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL]);
        SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL], 1);
        SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_LABEL], 0);
        scene->slotButtons[MAKERMATIC_SLOT_IMPORT].active = 0;
        u8 *help = GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_HELP_NAME);
        SetModeIfChanged(scene->base.helpText, help);
        FreeSaveDataBuffer(gSaveManager);
        AllocAndLoadSceneBuffer(gSaveManager, (u8 *)&target_021b5d24, gMakerMaticKind);
    } else {
        scene->base.control.flags |= SCENE_CONTROL_LOCKED;
        target_021c3d24[MAKERMATIC_GAME_LENGTH_BYTE] = (u8)scene->length;
        ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
        ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, 0x10, 1, 1);
        MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_OPEN_GAME_MAKER_B);
    }
}
