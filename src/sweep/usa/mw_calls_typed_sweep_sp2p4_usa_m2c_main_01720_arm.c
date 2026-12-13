/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneScriptControls main_02039d9c_usa_m2c_sweep_sp2p4_byte
#define UpdatePreviewPageWidget main_02039e48_usa_m2c_sweep_sp2p4_byte
#define DestructMenuWidget main_0203aa6c_usa_m2c_sweep_sp2p4_byte
#define DestructMenuWidgetDeleting main_0203ab78_usa_m2c_sweep_sp2p4_byte
#define gSaveManager target_021a2d24
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define gSaveManagerHigh target_021cad24
#define DestructImageBuffer target_01ff81fc
#define WriteCreationToFreeBlock target_0202c52c
#define WriteSaveRecord target_0202c6c4
#define WriteSaveRecordWithGroupSlots target_0202c854
#define SetRecordSlotHalfword target_0202a3dc
#define SetMenuSlotHalfword target_0202a434
#define SetSaveGroupEntry target_0202a460
#define WriteSaveRecordWithChecksum target_0202c7a0
#define DestroySoundHandle target_02005b70
#define DestructDisplayContainerBase target_02011b80
#define SwitchSaveCopy target_0202c2e8
#define FlushAndWriteSaveChecksum target_0202c364
#define ReleaseKeyboardSprites target_0203b2e8
#define AdvanceSequenceCounter target_02001c50
#define OperatorDelete_02002878 target_02002878
#define TickDisplayObject target_0200df2c
#define ReadSaveBlock target_0202c4e0
#define FinishPromptSprite target_0203a394
#define SetUpTutorialBalloon target_020440cc
#define gBackupDevice target_0219f920
#define IsLidOrWorkerIdle target_02007558
#define SetGroupAndFindUnused target_0202c4b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DestructImageBuffer();
 AdvanceSequenceCounter();
 OperatorDelete_02002878();
 DestroySoundHandle();
 TickDisplayObject();
 DestructDisplayContainerBase();
 DestructWidget_02012898();
 SetRecordSlotHalfword();
 SetMenuSlotHalfword();
 SetSaveGroupEntry();
 SwitchSaveCopy();
 FlushAndWriteSaveChecksum();
 ReadSaveBlock();
 WriteCreationToFreeBlock();
 WriteSaveRecord();
 WriteSaveRecordWithChecksum();
 WriteSaveRecordWithGroupSlots();
 FinishPromptSprite();
 ReleaseKeyboardSprites();
 SetUpTutorialBalloon();
 DestroyArray();
extern M2C_UNK target_020c1b7c;
extern M2C_UNK gBackupDevice;
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveManagerHigh;
s32 IsLidOrWorkerIdle();
s32 SetGroupAndFindUnused();

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_840_1_arm.c. */
void InitSceneScriptControls(void *arg0) {
    SetUpTutorialBalloon(((void *)arg0) + 0xEDC, M2C_FIELD(arg0, s32 *, 0x118), M2C_FIELD(arg0, s32 *, 0x11C), 0);
}

void UpdatePreviewPageWidget(void *arg0) {
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r1;

    TickDisplayObject();
    if (M2C_FIELD(arg0, u32 *, 0x170) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x188) != 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0xC) < 0x3C000) {
            return;
        }
        FinishPromptSprite(arg0);
        return;
    }
    if (IsLidOrWorkerIdle(&gBackupDevice) == 0) {
        return;
    }
    AdvanceSequenceCounter(((void *)arg0) + 0x174, 0);
    temp_r1 = M2C_FIELD(arg0, u32 *, 0x170);
    switch (temp_r1) {
    default:
        break;
    case 1:
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x174);
        switch (temp_r0) {
        case 2:
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            break;
        case 0:
            SwitchSaveCopy(&gSaveManager);
            break;
        case 1:
            FlushAndWriteSaveChecksum(&gSaveManager);
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x174);
        switch (temp_r0_2) {
        default:
            break;
        case 0:
            if (SetGroupAndFindUnused(&gSaveManager, M2C_FIELD(arg0, s32 *, 0x18C)) == 0) {
                M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            }
            break;
        case 1:
            ReadSaveBlock(&gSaveManager, M2C_FIELD(arg0, s32 *, 0x18C));
            break;
        case 2:
            switch (temp_r1) {
            default:
                break;
            case 2:
                WriteCreationToFreeBlock(&gSaveManager, 0);
                break;
            case 3:
                WriteSaveRecord(&gSaveManager, 0);
                break;
            case 4:
                WriteSaveRecordWithGroupSlots(&gSaveManager, 0);
                break;
            case 5:
                WriteCreationToFreeBlock(&gSaveManager, 0);
                break;
            case 6:
                WriteSaveRecord(&gSaveManager, 0);
                break;
            case 7:
                WriteSaveRecordWithGroupSlots(&gSaveManager, 0);
                break;
            case 8:
                WriteSaveRecordWithChecksum(&gSaveManager, 0);
                break;
            case 9:
                WriteCreationToFreeBlock(&gSaveManager, 1);
                break;
            case 10:
                WriteSaveRecord(&gSaveManager, 1);
                break;
            case 11:
                WriteSaveRecordWithGroupSlots(&gSaveManager, 1);
                break;
            case 12:
                WriteCreationToFreeBlock(&gSaveManager, 1);
                break;
            case 13:
                WriteSaveRecord(&gSaveManager, 1);
                break;
            case 14:
                WriteSaveRecordWithGroupSlots(&gSaveManager, 1);
                break;
            case 15:
                WriteSaveRecordWithChecksum(&gSaveManager, 1);
                break;
            case 16:
                WriteCreationToFreeBlock(&gSaveManager, 2);
                break;
            case 17:
                WriteSaveRecord(&gSaveManager, 2);
                break;
            case 18:
                WriteSaveRecordWithGroupSlots(&gSaveManager, 2);
                break;
            case 19:
                WriteCreationToFreeBlock(&gSaveManager, 2);
                break;
            case 20:
                WriteSaveRecord(&gSaveManager, 2);
                break;
            case 21:
                WriteSaveRecordWithGroupSlots(&gSaveManager, 2);
                break;
            case 22:
                WriteSaveRecordWithChecksum(&gSaveManager, 2);
                break;
            }
            break;
        case 3:
            SwitchSaveCopy(&gSaveManager);
            break;
        case 4:
            temp_r0_3 = temp_r1 - 5;
            switch (temp_r0_3) {
            default:
                break;
            case 0:
                SetRecordSlotHalfword(&gSaveManager, 0, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB30), 0);
                break;
            case 1:
                SetSaveGroupEntry(&gSaveManager, 0, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB3C), 0);
                break;
            case 2:
                SetMenuSlotHalfword(&gSaveManager, 0, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB48), 0);
                break;
            case 7:
                SetRecordSlotHalfword(&gSaveManager, 1, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB34), 0);
                break;
            case 8:
                SetSaveGroupEntry(&gSaveManager, 1, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB40), 0);
                break;
            case 9:
                SetMenuSlotHalfword(&gSaveManager, 1, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB4C), 0);
                break;
            case 14:
                SetRecordSlotHalfword(&gSaveManager, 2, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB38), 0);
                break;
            case 15:
                SetSaveGroupEntry(&gSaveManager, 2, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB44), 0);
                break;
            case 16:
                SetMenuSlotHalfword(&gSaveManager, 2, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB50), 0);
                break;
            }
            FlushAndWriteSaveChecksum(&gSaveManager);
            break;
        case 5:
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            break;
        }
        break;
    }
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) (M2C_FIELD(arg0, u32 *, 0x174) + 1);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_840_1_arm.c. */
M2C_UNK ** DestructMenuWidget(M2C_UNK **arg0) {
    *arg0 = &target_020c1b7c;
    ReleaseKeyboardSprites();
    DestructWidget_02012898(((void *)arg0) + 0xB360);
    DestructWidget_02012898(((void *)arg0) + 0xB1F0);
    DestructWidget_02012898(((void *)arg0) + 0xB080);
    DestructWidget_02012898(((void *)arg0) + 0xAF10);
    DestructWidget_02012898(((void *)arg0) + 0xADA0);
    DestructWidget_02012898(((void *)arg0) + 0xAC30);
    DestroyArray(((void *)arg0) + 0x7870, 0x24, 0x170, DestructWidget_02012898);
    DestructWidget_02012898(((void *)arg0) + 0x7700);
    DestroyArray(((void *)arg0) + 0x68A0, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x6450, 3, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x6E0, 0x41, 0x170, DestructWidget_02012898);
    DestroySoundHandle(((void *)arg0) + 0x6D8);
    DestroyArray(((void *)arg0) + 0x138, 0x24, 0x28, DestructImageBuffer);
    DestructImageBuffer(((void *)arg0) + 0x110);
    DestructImageBuffer(((void *)arg0) + 0xE8);
    DestructDisplayContainerBase(arg0);
    return arg0;
}

M2C_UNK ** DestructMenuWidgetDeleting(M2C_UNK **arg0) {
    *arg0 = &target_020c1b7c;
    ReleaseKeyboardSprites();
    DestructWidget_02012898(((void *)arg0) + 0xB360);
    DestructWidget_02012898(((void *)arg0) + 0xB1F0);
    DestructWidget_02012898(((void *)arg0) + 0xB080);
    DestructWidget_02012898(((void *)arg0) + 0xAF10);
    DestructWidget_02012898(((void *)arg0) + 0xADA0);
    DestructWidget_02012898(((void *)arg0) + 0xAC30);
    DestroyArray(((void *)arg0) + 0x7870, 0x24, 0x170, DestructWidget_02012898);
    DestructWidget_02012898(((void *)arg0) + 0x7700);
    DestroyArray(((void *)arg0) + 0x68A0, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x6450, 3, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x6E0, 0x41, 0x170, DestructWidget_02012898);
    DestroySoundHandle(((void *)arg0) + 0x6D8);
    DestroyArray(((void *)arg0) + 0x138, 0x24, 0x28, DestructImageBuffer);
    DestructImageBuffer(((void *)arg0) + 0x110);
    DestructImageBuffer(((void *)arg0) + 0xE8);
    DestructDisplayContainerBase(arg0);
    OperatorDelete_02002878(arg0);
    return arg0;
}

