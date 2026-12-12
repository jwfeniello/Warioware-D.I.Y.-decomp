/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnGraphicsCanvasTouchDrag ov017_021e675c_usa_variable_lifetimes
#define ApplySpriteOnce target_02005bbc
#define DrawCanvasBrushLine target_02013418
#define GetTouchYRelative_021e5dbc target_021e5dbc
#define GetClampedRowOffsetX target_021f5cd8
#define GetClampedRowOffsetY target_021f5d20
#define ClampGraphicsSelectionX target_021f5d68
#define ClampGraphicsSelectionY target_021f5da8
#define GetGraphicsToolPaletteOffset target_021f5de8
#define GetTouchHistoryEntry target_02005950
#define ResetEditorIdleTimer target_02039d3c
#define CheckGraphicsToolRestriction target_021f5f7c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ApplySpriteOnce();
 DrawCanvasBrushLine();
 ResetEditorIdleTimer();
 target_021e69cc();
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern s32 target_021a2c88;
s16 GetTouchYRelative_021e5dbc();
s32 GetClampedRowOffsetX();
s32 GetClampedRowOffsetY();
s32 ClampGraphicsSelectionX();
s32 ClampGraphicsSelectionY();
s32 GetGraphicsToolPaletteOffset();
s32 CheckGraphicsToolRestriction();
u16 * GetTouchHistoryEntry();

void OnGraphicsCanvasTouchDrag(void *arg0, void *arg1) {
    s16 temp_r0;
    s16 temp_r1;
    s16 temp_r4;

    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r9;
    u8 temp_r6;

    if ((CheckGraphicsToolRestriction() == 0) && (M2C_FIELD(arg0, u8 *, 0x1CDA0) != 0)) {
        temp_r6 = M2C_FIELD(arg1, u8 *, 0x1E);
        temp_r4 = M2C_FIELD(arg1, s16 *, 0x10);
        var_r4 = GetClampedRowOffsetX(arg0, (s16) (*GetTouchHistoryEntry(&target_020c97d8, temp_r6 + 1) - temp_r4));
        var_r5 = GetClampedRowOffsetY(arg0, GetTouchYRelative_021e5dbc(arg1, temp_r6 + 1));
        temp_r4 = M2C_FIELD(arg1, s16 *, 0x10);
        var_r6 = GetClampedRowOffsetX(arg0, (s16) (*GetTouchHistoryEntry(&target_020c97d8, temp_r6) - temp_r4));
        var_r9 = GetClampedRowOffsetY(arg0, GetTouchYRelative_021e5dbc(arg1, temp_r6));
        if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
            var_r0 = M2C_FIELD(&target_020c975c, s32 *, 0);
        } else {
            var_r0 = 0;
        }
        if (var_r0 & 0x300) {
            var_r4 = ClampGraphicsSelectionX(arg0, (var_r4 + 4) & ~7);
            var_r5 = ClampGraphicsSelectionY(arg0, (var_r5 + 4) & ~7);
            var_r6 = ClampGraphicsSelectionX(arg0, (var_r6 + 4) & ~7);
            var_r9 = ClampGraphicsSelectionY(arg0, (var_r9 + 4) & ~7);
        }
        temp_r1 = M2C_FIELD(arg0, s16 *, 0x2C62);
        switch (temp_r1) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            if (M2C_FIELD(arg0, s32 *, 0x1CD94) == 1) {
                ApplySpriteOnce(arg0 + 0x2B74, (s16) (temp_r1 + 0xB0));
                DrawCanvasBrushLine(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), var_r4, var_r5, var_r6, var_r9, GetGraphicsToolPaletteOffset(arg0));
            }
            break;
        case 9:
            temp_r0 = M2C_FIELD(arg0, s16 *, 0x5DF6);
            if ((temp_r0 != 3) && (temp_r0 != 4)) {
                if (M2C_FIELD(arg0, s32 *, 0x1CD94) == 0x12) {
                    ApplySpriteOnce(arg0 + 0x2B74, 0xA0);
                    DrawCanvasBrushLine(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), var_r4, var_r5, var_r6, var_r9, GetGraphicsToolPaletteOffset(arg0));
                }
            }
            break;
        }
        ResetEditorIdleTimer(arg0);
        target_021e69cc(arg0, arg1);
    }
}
