/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneScriptControls main_02039d9c_usa_m2c_sweep_sp2p4_byte
#define UpdatePreviewPageWidget main_02039e48_usa_m2c_sweep_sp2p4_byte
#define DestructMenuWidget main_0203aa6c_usa_m2c_sweep_sp2p4_byte
#define DestructMenuWidgetDeleting main_0203ab78_usa_m2c_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructImageBuffer target_01ff81fc
#define WriteSaveRecordGroupToCard target_0202c52c
#define WriteSaveRecord target_0202c6c4
#define WriteSaveRecordWithGroupSlots target_0202c854
#define SetRecordSlotHalfword target_0202a3dc
#define SetMenuSlotHalfword target_0202a434
#define SetSaveGroupEntry target_0202a460
#define WriteSaveRecordWithChecksum target_0202c7a0
#define DestroySoundHandle target_02005b70
#define DestructWidgetList_02011b80 target_02011b80
#define AdvancePreviewPage target_0202c2e8
#define FlushAndWriteSaveChecksum target_0202c364
#define ReleaseWidgetBuffers target_0203b2e8
#define AdvanceSequenceCounter target_02001c50
#define OperatorDelete_02002878 target_02002878
#define AdvanceComponentTimeIfActive target_0200df2c
#define ReadSaveBlock target_0202c4e0
#define FireWidgetCallbackAndPlaySound target_0203a394
#define InitializeWidgetGroups target_020440cc
#define IsLidOrWorkerIdle target_02007558
#define SetGroupAndFindUnused target_0202c4b0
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
 AdvanceSequenceCounter();
 OperatorDelete_02002878();
 DestroySoundHandle();
 AdvanceComponentTimeIfActive();
 DestructWidgetList_02011b80();
 DestructWidget_02012898();
 SetRecordSlotHalfword();
 SetMenuSlotHalfword();
 SetSaveGroupEntry();
 AdvancePreviewPage();
 FlushAndWriteSaveChecksum();
 ReadSaveBlock();
 WriteSaveRecordGroupToCard();
 WriteSaveRecord();
 WriteSaveRecordWithChecksum();
 WriteSaveRecordWithGroupSlots();
 FireWidgetCallbackAndPlaySound();
 ReleaseWidgetBuffers();
 InitializeWidgetGroups();
 DestroyArray();
extern M2C_UNK target_020c1b7c;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
s32 IsLidOrWorkerIdle();
s32 SetGroupAndFindUnused();

void InitSceneScriptControls(void *arg0) {
    InitializeWidgetGroups(((void *)arg0) + 0xEDC, M2C_FIELD(arg0, s32 *, 0x118), M2C_FIELD(arg0, s32 *, 0x11C), 0);
}

void UpdatePreviewPageWidget(void *arg0) {
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r1;

    AdvanceComponentTimeIfActive();
    if (M2C_FIELD(arg0, u32 *, 0x170) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x188) != 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0xC) < 0x3C000) {
            return;
        }
        FireWidgetCallbackAndPlaySound(arg0);
        return;
    }
    if (IsLidOrWorkerIdle(&target_0219f920) == 0) {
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
            AdvancePreviewPage(&target_021a2d24);
            break;
        case 1:
            FlushAndWriteSaveChecksum(&target_021a2d24);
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
            if (SetGroupAndFindUnused(&target_021a2d24, M2C_FIELD(arg0, s32 *, 0x18C)) == 0) {
                M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            }
            break;
        case 1:
            ReadSaveBlock(&target_021a2d24, M2C_FIELD(arg0, s32 *, 0x18C));
            break;
        case 2:
            switch (temp_r1) {
            default:
                break;
            case 2:
                WriteSaveRecordGroupToCard(&target_021a2d24, 0);
                break;
            case 3:
                WriteSaveRecord(&target_021a2d24, 0);
                break;
            case 4:
                WriteSaveRecordWithGroupSlots(&target_021a2d24, 0);
                break;
            case 5:
                WriteSaveRecordGroupToCard(&target_021a2d24, 0);
                break;
            case 6:
                WriteSaveRecord(&target_021a2d24, 0);
                break;
            case 7:
                WriteSaveRecordWithGroupSlots(&target_021a2d24, 0);
                break;
            case 8:
                WriteSaveRecordWithChecksum(&target_021a2d24, 0);
                break;
            case 9:
                WriteSaveRecordGroupToCard(&target_021a2d24, 1);
                break;
            case 10:
                WriteSaveRecord(&target_021a2d24, 1);
                break;
            case 11:
                WriteSaveRecordWithGroupSlots(&target_021a2d24, 1);
                break;
            case 12:
                WriteSaveRecordGroupToCard(&target_021a2d24, 1);
                break;
            case 13:
                WriteSaveRecord(&target_021a2d24, 1);
                break;
            case 14:
                WriteSaveRecordWithGroupSlots(&target_021a2d24, 1);
                break;
            case 15:
                WriteSaveRecordWithChecksum(&target_021a2d24, 1);
                break;
            case 16:
                WriteSaveRecordGroupToCard(&target_021a2d24, 2);
                break;
            case 17:
                WriteSaveRecord(&target_021a2d24, 2);
                break;
            case 18:
                WriteSaveRecordWithGroupSlots(&target_021a2d24, 2);
                break;
            case 19:
                WriteSaveRecordGroupToCard(&target_021a2d24, 2);
                break;
            case 20:
                WriteSaveRecord(&target_021a2d24, 2);
                break;
            case 21:
                WriteSaveRecordWithGroupSlots(&target_021a2d24, 2);
                break;
            case 22:
                WriteSaveRecordWithChecksum(&target_021a2d24, 2);
                break;
            }
            break;
        case 3:
            AdvancePreviewPage(&target_021a2d24);
            break;
        case 4:
            temp_r0_3 = temp_r1 - 5;
            switch (temp_r0_3) {
            default:
                break;
            case 0:
                SetRecordSlotHalfword(&target_021a2d24, 0, M2C_FIELD(&target_021cad24, s32 *, 0xB30), 0);
                break;
            case 1:
                SetSaveGroupEntry(&target_021a2d24, 0, M2C_FIELD(&target_021cad24, s32 *, 0xB3C), 0);
                break;
            case 2:
                SetMenuSlotHalfword(&target_021a2d24, 0, M2C_FIELD(&target_021cad24, s32 *, 0xB48), 0);
                break;
            case 7:
                SetRecordSlotHalfword(&target_021a2d24, 1, M2C_FIELD(&target_021cad24, s32 *, 0xB34), 0);
                break;
            case 8:
                SetSaveGroupEntry(&target_021a2d24, 1, M2C_FIELD(&target_021cad24, s32 *, 0xB40), 0);
                break;
            case 9:
                SetMenuSlotHalfword(&target_021a2d24, 1, M2C_FIELD(&target_021cad24, s32 *, 0xB4C), 0);
                break;
            case 14:
                SetRecordSlotHalfword(&target_021a2d24, 2, M2C_FIELD(&target_021cad24, s32 *, 0xB38), 0);
                break;
            case 15:
                SetSaveGroupEntry(&target_021a2d24, 2, M2C_FIELD(&target_021cad24, s32 *, 0xB44), 0);
                break;
            case 16:
                SetMenuSlotHalfword(&target_021a2d24, 2, M2C_FIELD(&target_021cad24, s32 *, 0xB50), 0);
                break;
            }
            FlushAndWriteSaveChecksum(&target_021a2d24);
            break;
        case 5:
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            break;
        }
        break;
    }
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) (M2C_FIELD(arg0, u32 *, 0x174) + 1);
}

M2C_UNK ** DestructMenuWidget(M2C_UNK **arg0) {
    *arg0 = &target_020c1b7c;
    ReleaseWidgetBuffers();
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
    DestructWidgetList_02011b80(arg0);
    return arg0;
}

M2C_UNK ** DestructMenuWidgetDeleting(M2C_UNK **arg0) {
    *arg0 = &target_020c1b7c;
    ReleaseWidgetBuffers();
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
    DestructWidgetList_02011b80(arg0);
    OperatorDelete_02002878(arg0);
    return arg0;
}

