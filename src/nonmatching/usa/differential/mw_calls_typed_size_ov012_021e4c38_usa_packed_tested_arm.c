/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerImportAnimationChooser ov012_021e4c38_usa_packed_v0
#define SetControlVisibility target_0200ea20
#define gSaveWriteRecord target_021cb850
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define CopyCanvasToVram target_01ff8724
#define FillTilemapRange target_02008e20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define SetModeIfChanged target_020176c4
#define DrawSpriteText_020376c4 target_020376c4
#define DrawEditorPromptBackground target_02038ca0
#define RenderObjectThumbnail target_021e75e4
#define LayoutMakerAnimationPreviews target_021e896c
#define UpdateMakerImportAnimationsButton target_021e94fc
#define DrawMakerImportAnimationRow target_021e95a0
#define gBgLayers target_021a0ad0
#define gMakerObject target_021a2c98
#define GetSpriteTileNumber target_0200aa84
#define GetObjectArtName target_02031018
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ConstructImageBuffer();
M2C_UNK DestructImageBuffer();
M2C_UNK InitCanvasSurface();
M2C_UNK FillCanvas();
M2C_UNK CopyCanvasToVram();
M2C_UNK FillTilemapRange();
M2C_UNK SetControlVisibility();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
M2C_UNK SetEntryAnimation();
M2C_UNK SetModeIfChanged();
M2C_UNK DrawSpriteText_020376c4();
M2C_UNK DrawEditorPromptBackground();
M2C_UNK RenderObjectThumbnail();
M2C_UNK LayoutMakerAnimationPreviews();
M2C_UNK UpdateMakerImportAnimationsButton();
M2C_UNK DrawMakerImportAnimationRow();
extern M2C_UNK *gSaveWriteRecord;
extern M2C_UNK gBgLayers;
extern M2C_UNK gMessageBank;
extern s32 gMakerObject;
s32 GetSpriteTileNumber();
s32 GetMessageString();
s32 GetObjectArtName();
s32 GetObjectArtFrameCount();

void OpenMakerImportAnimationChooser(void *arg0) {
    struct PackedBits7_1 { unsigned char : 7; unsigned char value : 1; };
    M2C_UNK sp4;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r4;
    s32 var_r7;
    s32 var_r9;
    u8 temp_r6;
    void *temp_r5;

    ((struct PackedBits7_1 *)&(M2C_FIELD(arg0, u8 *, 0x58)))->value = 0;
    DrawEditorPromptBackground(arg0, arg0 + 0x2578, GetMessageString(&gMessageBank, 0xA0017));
    ConstructImageBuffer(&sp4);
    InitCanvasSurface(&sp4, 4, 4);
    FillCanvas(&sp4, 0);
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x5EC8);
    var_r7 = 0;
    temp_r5 = arg0 + 0x64A4;
    do {
        temp_r0 = GetObjectArtFrameCount(gSaveWriteRecord, (s32) temp_r6, var_r7);
        if (temp_r0 >= 1) {
            var_r9 = 1;
        } else {
            var_r9 = 0;
        }
        if (var_r9 != 0) {
            DrawSpriteText_020376c4(((var_r7 + 8) * 0x170) + (s32) temp_r5, GetObjectArtName(gSaveWriteRecord, temp_r6, var_r7), 0xE);
            RenderObjectThumbnail(arg0, gSaveWriteRecord, &sp4, temp_r6, var_r7);
            CopyCanvasToVram(&sp4, 0x18, GetSpriteTileNumber(((var_r7 + 4) * 0x170) + (s32) temp_r5 + 0xC8) << 7);
        }
        SetControlVisibility((void *) ((var_r7 * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 4) * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 8) * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 0xC) * 0x170) + (s32) temp_r5), var_r9);
        temp_r4 = (var_r7 + 0x10) * 0x170;
        SetControlVisibility(temp_r5 + temp_r4, var_r9);
        SetControlVisibility((void *) (((var_r7 + 0x14) * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 0x18) * 0x170) + (s32) temp_r5), var_r9);
        SetEntryAnimation(temp_r5 + temp_r4, 0, temp_r0);
        var_r7 += 1;
    } while (var_r7 < 4);
    var_r4 = 0;
    do {
        DrawMakerImportAnimationRow(arg0, var_r4);
        var_r4 += 1;
    } while (var_r4 < 4);
    UpdateMakerImportAnimationsButton(arg0);
    SetControlVisibility(arg0 + 0x47A4, 0);
    SetControlVisibility(arg0 + 0x63CC, 1);
    LayoutMakerAnimationPreviews(arg0, gMakerObject, 1);
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xD6F4, 8, 0, 8, 4);
    FillTilemapRange(&gBgLayers, 0);
    SetModeIfChanged(arg0 + 0x22E4, GetMessageString(&gMessageBank, 0xB0002));
    DestructImageBuffer(&sp4);
}

