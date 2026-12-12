/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickDelayedTransferSound ov005_02201d80_usa_m2c_records_members_sweep_sp2p4_natural
#define UpdateTransferRecordPreview ov005_022022e4_usa_m2c_records_members_sweep_sp2p4_natural
#define UpdatePreviewWorker target_0202c054
#define IsSaveRecordMatch target_02040094
#define IsTransferWidgetActive target_02202b54
#define PlaySoundEffect target_02005ba4
#define CopyRecordPreviewTiles target_02042790
#define SetTransferSelectionControlVisibility target_02201cac
#define LoadTransferSelectionPreview target_02202018
#define OpenTransferRecordEntryPreview target_022021d4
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_UpdatePreviewWorker_arg0 {
    u8 padding_0[166680];
    u32 field_28b18;
    u8 padding_28b1c[72];
    u32 field_28b64;
};
struct Data_IsSaveRecordMatch_arg0 {
    u8 padding_0[39300];
    u32 field_9984;
    u8 padding_9988[20];
    u16 field_999c;
    u8 padding_999e[66];
    u32 field_99e0;
};
struct Data_CopyRecordPreviewTiles_arg0 {
    u8 padding_0[216];
    u32 field_d8;
};
struct Data_func_ov005_02201d80_arg0 {
    u8 padding_0[310160];
    s32 field_4bb90;
    u32 field_4bb94;
    u8 field_4bb98;
};
struct Data_func_ov005_02202018_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[133432];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24472];
    u32 field_28e30;
    s32 field_28e34;
    u8 field_28e38;
    u8 padding_28e39[3];
    u32 field_28e3c;
};
struct Data_func_ov005_022021d4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[166];
    u32 field_25f8;
    u8 padding_25fc[157716];
    u8 field_28e10;
    u8 padding_28e11[1];
    u8 field_28e12;
    u8 padding_28e13[1];
    u32 field_28e14;
    u32 field_28e18;
    u32 field_28e1c;
    u32 field_28e20;
    u32 field_28e24;
    u32 field_28e28;
};
struct Data_func_ov005_022022e4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[2];
    u32 field_2554;
    u8 padding_2558[84];
    u8 field_25ac;
    u8 padding_25ad[49];
    u8 field_25de;
    u8 padding_25df[25];
    u32 field_25f8;
    u8 padding_25fc[93208];
    u8 field_19214;
    u8 padding_19215[39279];
    s32 field_22b84;
    u8 padding_22b88[25224];
    u8 field_28e10;
    u8 field_28e11;
    u8 padding_28e12[14];
    u32 field_28e20;
    u32 field_28e24;
    u32 field_28e28;
    s32 field_28e2c;
};
struct Data_func_ov005_02202b54_arg0 {
    u8 padding_0[504];
    u32 field_1f8;
    u32 field_1fc;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a2d24;
extern s32 target_021a5d24;
s32 UpdatePreviewWorker(struct Data_UpdatePreviewWorker_arg0 *, M2C_UNK *);
s32 IsSaveRecordMatch(struct Data_IsSaveRecordMatch_arg0 *, s32);
s32 IsTransferWidgetActive(struct Data_func_ov005_02202b54_arg0 *);
void PlaySoundEffect(void *, s32);
void CopyRecordPreviewTiles(struct Data_CopyRecordPreviewTiles_arg0 *, M2C_UNK *);
void SetTransferSelectionControlVisibility(void *, s32, s32);
void LoadTransferSelectionPreview(struct Data_func_ov005_02202018_arg0 *);
void OpenTransferRecordEntryPreview(struct Data_func_ov005_022021d4_arg0 *, s32, s32, u32);

void TickDelayedTransferSound(struct Data_func_ov005_02201d80_arg0 *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;

    if ((arg0->field_4bb98 != 0) && (IsTransferWidgetActive((struct Data_func_ov005_02202b54_arg0 *) arg0) == 0)) {
        return;
    }
    temp_r0 = arg0->field_4bb90;
    if (temp_r0 <= 0) {
        return;
    }
    temp_r0_2 = temp_r0 - 1;
    arg0->field_4bb90 = temp_r0_2;
    if (temp_r0_2 != 0) {
        return;
    }
    PlaySoundEffect(&arg0->padding_0[0x4BB88], (s32) arg0->field_4bb94);
}

void UpdateTransferRecordPreview(struct Data_func_ov005_022022e4_arg0 *arg0) {
    s32 temp_r0;
    s32 temp_r1_4;
    u32 temp_r1;
    u32 temp_r1_2;
    u32 temp_r1_3;

    temp_r1 = arg0->field_25f8;
    if (temp_r1 != 0) {
        arg0->field_25f8 = temp_r1 - 1;
    }
    if ((arg0->field_28e10 == 0) && (arg0->field_2551 == 0)) {
        if (UpdatePreviewWorker((struct Data_UpdatePreviewWorker_arg0 *) &target_021a2d24, &target_021a5d24) != 0) {
            arg0->field_2551 = 1;
        }
    }
    if ((arg0->field_28e10 != 0) && (UpdatePreviewWorker((struct Data_UpdatePreviewWorker_arg0 *) &target_021a2d24, &target_021a5d24) != 0)) {
        arg0->field_28e10 = 0;
        arg0->field_2551 = 1;
        temp_r1_2 = arg0->field_28e20;
        if (temp_r1_2 != 3) {
            OpenTransferRecordEntryPreview((struct Data_func_ov005_022021d4_arg0 *) arg0, (s32) temp_r1_2, (s32) arg0->field_28e24, arg0->field_28e28);
            arg0->field_28e20 = 3;
        }
    }
    if (arg0->field_28e11 != 0) {
        temp_r0 = arg0->field_28e2c;
        if (temp_r0 < 1) {
            arg0->field_28e2c = temp_r0 + 1;
        } else {
            arg0->field_28e11 = 0;
            LoadTransferSelectionPreview((struct Data_func_ov005_02202018_arg0 *) arg0);
        }
    }
    if (arg0->field_2551 != 0) {
        temp_r1_3 = arg0->field_2554;
        if (temp_r1_3 != 0) {
            if (arg0->field_25f8 != 0) {
                return;
            }
            CopyRecordPreviewTiles((struct Data_CopyRecordPreviewTiles_arg0 *) (&arg0->padding_0[0x3DC] + 0x22800), (s32 *) temp_r1_3);
            if (((u32) (arg0->field_19214 << 0x1C) >> 0x1F) != 0) {
                temp_r1_4 = arg0->field_22b84;
                if ((temp_r1_4 >= 0) && (arg0->field_25de != 0) && ((arg0->field_25ac == 0) || (IsSaveRecordMatch((struct Data_IsSaveRecordMatch_arg0 *) (&arg0->padding_0[0x1F4] + 0x19000), temp_r1_4) == 0))) {
                    SetTransferSelectionControlVisibility(arg0, 1, 0);
                }
            }
            arg0->field_2554 = 0;
        }
    }
}

