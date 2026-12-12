/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupGraphicsCanvasView ov017_021e495c_usa_field_method_indexed_raw
#define FillBufferRange target_01ff8398
#define WritePackedTileRegion target_01ff8bc4
#define GetGraphicsToolPaletteOffset target_021f5de8
#define InitCanvasSurface target_01ff82f0
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define CopySurfacePixelRegion target_01ff84c8
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSelectionFrame target_021f2d0c
#define DrawScaledTileMask target_01ff8f88
#define DrawTileGraphicToLayers target_020169b0
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define SetZoomLevelIcon target_021f3518
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Vec { s32 v[2]; };

struct Obj {
    u8 pad0[0x14];
    s16 active;
    u8 pad16[2];
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    u8 pad28[0x80 - 0x28];
};

struct Object_02012c1c {
    u8 storage[0x80];
    void method_02012c1c(Obj *obj);
};

struct Base0 { u8 pad[0x38]; };
struct Base1 { u8 pad[4]; };
struct Derived : Base0, Base1 {};
struct Fader {
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void SetSpeed(s32 v);
};

extern "C" {
s32 GetGraphicsToolPaletteOffset(u8 *self);
void DrawSelectionFrame(u8 *self);
extern u8 target_021a2b63;
extern s32 target_021a2b8c;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2c84;
extern s32 target_021a2c94;
extern u8 target_02202600[];
void DestructImageBuffer(void *p);
void ConstructImageBuffer(void *p);
void InitCanvasSurface(void *p, s32 w, s32 h);
void FillBufferRange(void *p, s32 v);
void CopySurfacePixelRegion(void *p, s32 a, s32 b, s32 c, s32 d, void *e, s32 f, s32 g);
void WritePackedTileRegion(void *p, s32 v);
void DrawScaledTileMask(void *p, s32 a, s32 b, s32 c, s32 d);
void SetSpriteAnimationIndex(void *p, s16 v);
void DrawTileGraphicToLayers(void *p, s32 x, s32 y, s32 a, s32 b, s32 c, s32 d);
void ClampCanvasScrollAndUpdateArrows(u8 *self);
void target_021f311c(u8 *self);
void SetZoomLevelIcon(u8 *self);
}

#define AT(T, off) (*(T *)(self + (off)))
#define G2(off) (*(s32 *)(target_02202600 + (off)))
#define OBJS ((Obj (*)[2])(self + 0x1ce40))
#define CUR_OBJ (&OBJS[arg1][AT(s32, 0x1dd40)])

extern "C" void SetupGraphicsCanvasView(u8 *self, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
{
    u8 buf74[0x28];
    u8 buf4c[0x28];
    Vec p0, p1, p2, p3, p4, p5;
    s32 i;

    AT(s32, 0x1dd54) = arg2;
    AT(s32, 0x1dd58) = arg3;
    AT(s32, 0x1dd5c) = arg4;
    AT(s32, 0x1dd60) = arg5;
    AT(s32, 0x1dd64) = AT(s32, 0x1dd54) / 2;
    AT(s32, 0x1dd68) = AT(s32, 0x1dd58) / 2;
    AT(s32, 0x1dd8c) = arg6;
    AT(s32, 0x1dd98) = AT(s32, 0x1dd84) << 12;
    for (i = 0; i < 2; i++) {
        OBJS[arg1][i].active = 1;
        InitCanvasSurface(&OBJS[arg1][i], AT(s32, 0x1dd54) / 8, AT(s32, 0x1dd58) / 8);
        OBJS[arg1][i].left = (arg2 - arg4) / 2;
        OBJS[arg1][i].top = (arg3 - arg5) / 2;
        OBJS[arg1][i].right = (arg2 + arg4) / 2;
        OBJS[arg1][i].bottom = (arg3 + arg5) / 2;
    }
    if (arg7 != 0) {
        if (AT(u8, 0x1cd9c) != 0) {
            FillBufferRange(CUR_OBJ, 0);
            WritePackedTileRegion(CUR_OBJ, arg7);
        } else {
            switch (target_021a2c94) {
            case 2:
                FillBufferRange(CUR_OBJ, 0);
                DrawScaledTileMask(CUR_OBJ, arg7, 0xe, 1, 1);
                break;
            case 3:
                FillBufferRange(CUR_OBJ, GetGraphicsToolPaletteOffset(self));
                if (target_021a2b63 == 0) {
                    ConstructImageBuffer(buf74);
                    InitCanvasSurface(buf74, 0x18, 0x10);
                    WritePackedTileRegion(buf74, arg7);
                    CopySurfacePixelRegion(CUR_OBJ, 0, 0, target_021a2c84 << 3, target_021a2bc0 << 3, buf74,
                                    target_021a2bc4 << 3, target_021a2b8c << 3);
                    DestructImageBuffer(buf74);
                }
                break;
            case 4:
                FillBufferRange(CUR_OBJ, GetGraphicsToolPaletteOffset(self));
                if (target_021a2b63 == 0) {
                    s32 n;
                    ConstructImageBuffer(buf4c);
                    n = (AT(s32, 0x1cd90) + 1) * 2;
                    InitCanvasSurface(buf4c, n, n);
                    WritePackedTileRegion(buf4c, arg7);
                    CopySurfacePixelRegion(CUR_OBJ, 0, 0, target_021a2c84 << 3, target_021a2bc0 << 3, buf4c,
                                    target_021a2bc4 << 3, target_021a2b8c << 3);
                    DestructImageBuffer(buf4c);
                }
                break;
            case 5:
                break;
            case 0:
            case 1:
            default:
                FillBufferRange(CUR_OBJ, 0);
                WritePackedTileRegion(CUR_OBJ, arg7);
                break;
            }
        }
    } else {
        FillBufferRange(CUR_OBJ, GetGraphicsToolPaletteOffset(self));
    }
    ((Object_02012c1c *)(self + 0x1d240))[arg1].method_02012c1c(CUR_OBJ);
    ((Object_02012c1c *)(self + 0x1d440))[arg1].method_02012c1c(CUR_OBJ);
    {
        s32 sc = AT(s32, 0x1dd84);
        s32 w = sc * AT(s32, 0x1dd5c);
        s32 h = sc * AT(s32, 0x1dd60);
        if (w > AT(s32, 0x1dddc))
            w = AT(s32, 0x1dddc);
        if (h > AT(s32, 0x1dde0))
            h = AT(s32, 0x1dde0);
        s32 px = AT(s32, 0x1dd44);
        s32 py = AT(s32, 0x1dd48);
        AT(s16, 0x1b984) = px + 0x80;
        AT(s16, 0x1b986) = py + 0x60;
        AT(s16, 0x1b98a) = w / 2;
        AT(s16, 0x1b98c) = h / 2;
    }
    AT(Base1 *, 0x1b9c8) = (Derived *)self;
    p0.v[0] = G2(0x2d8);
    p0.v[1] = G2(0x2dc) - 0x70;
    AT(Vec, 0x1b9dc) = p0;
    p1.v[0] = G2(0x2d0);
    p1.v[1] = G2(0x2d4) - 0x70;
    AT(Vec, 0x1b9f4) = p1;
    p2.v[0] = G2(0x2c8);
    p2.v[1] = G2(0x2cc) - 0x70;
    AT(Vec, 0x1b9e4) = p2;
    p3.v[0] = G2(0x2c0);
    p3.v[1] = G2(0x2c4) - 0x70;
    AT(Vec, 0x1b9fc) = p3;
    p4.v[0] = G2(0x2b8);
    p4.v[1] = G2(0x2bc) - 0x70;
    AT(Vec, 0x1ba04) = p4;
    p5.v[0] = G2(0x598);
    p5.v[1] = G2(0x59c) - 0x70;
    AT(Vec, 0x1b9ec) = p5;
    AT(u8, 0x1b991) |= 8;
    DrawTileGraphicToLayers(self + 0x1cdd4 + arg1 * 0xc,
                    (0x100 - AT(s32, 0x1dd54)) / 8 / 2 + AT(s32, 0x1dd44) / 8,
                    (0xc0 - AT(s32, 0x1dd58)) / 8 / 2 + AT(s32, 0x1dd48) / 8, 0, 1, 0, 0);
    ClampCanvasScrollAndUpdateArrows(self);
    DrawSelectionFrame(self);
    target_021f311c(self);
    SetZoomLevelIcon(self);
    {
        s16 a = AT(s32, 0x1dd84) == AT(s32, 0x1dd90) ? 0xce : 0xcb;
        s16 b = AT(s32, 0x1dd84) == AT(s32, 0x1dd94) ? 0xd2 : 0xcf;
        SetSpriteAnimationIndex(self + 0xb550, a);
        SetSpriteAnimationIndex(self + 0xb6c0, b);
    }
    ((Fader *)(self + 0xb488))->SetSpeed(0x4000);
    ((Fader *)(self + 0xb5f8))->SetSpeed(0x4000);
    AT(u8, 0x1cd9e) = 1;
}
