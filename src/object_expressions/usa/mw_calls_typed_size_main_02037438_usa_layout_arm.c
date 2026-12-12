/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapRegion main_02037438_usa_layout
#define CopyTilemapRectangle target_0200906c
#define FillTileRectRange target_02009578
#define FillTilemapSequence target_02009770
#define SetWidgetValueAndAnimate target_02039324
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK target_021a0b48;
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void FillTileRectRange(void *, u32, u32, s32, s32, s32);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void SetWidgetValueAndAnimate(void *, s32);

void FillTilemapRegion(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[9164];
        s32 field_23cc;
        s32 field_23d0;
        s32 field_23d4;
        u8 reserved_23d8[13];
        u8 field_23e5;
    };
    struct ObjectFields *object=(struct ObjectFields *)arg0;

    s32 outgoing_c;
    s32 outgoing_8;
    void *outgoing_4;
    u32 outgoing_0;
    s32 temp_r1;
    s32 var_r2;

    temp_r1 = object->field_23d4;
    if (temp_r1 != 0) {
        SetWidgetValueAndAnimate(arg0, temp_r1);
        object->field_23d4 = 0;
    }
    if ((object->field_23e5 != 0) && (object->field_23cc == object->field_23d0)) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    outgoing_0 = 4;
    outgoing_4 = arg0 + 0x238C;
    outgoing_8 = 0;
    outgoing_c = var_r2 * 4;
    CopyTilemapRectangle(&target_021a0b48, 0, 0x14, 0x20U, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    outgoing_0 = 0x1B;
    outgoing_4 = 3;
    FillTilemapSequence(&target_021a0b48, 4U, 0x15, 0xD010U, outgoing_0, (u32) outgoing_4);
    outgoing_0 = 4;
    outgoing_4 = 0xD;
    FillTileRectRange(&target_021a0b48, 3U, 0x14U, 0x1D, (s32) outgoing_0, (s32) outgoing_4);
}

