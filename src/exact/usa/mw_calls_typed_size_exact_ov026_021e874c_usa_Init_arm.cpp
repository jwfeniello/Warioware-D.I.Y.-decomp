/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Init ov026_021e874c_usa_Init
#define LoadScreenTilemap target_02009380
#define CheckFileExistsWhenIdle target_0200604c
#define sprintf target_020ab084
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define SetLayerBlendAlpha target_021ed220
#define LoadTwoResources target_0200136c
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define FillTilemapRange target_02008e20
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetStageLayerBlendLevel target_021ed250
#define StartSceneMotionTracks target_021ed280
#define DoNothing_021ed298 target_021ed298
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))

extern "C" void LoadTwoResources(void *);
extern "C" void sprintf(char *, const char *, ...);
extern "C" void LoadScreenTilemap(void *, const void *, s32, s32);
extern "C" void InitCanvasSurface(void *, s32, s32);
extern "C" void FillBufferRange(void *, s32);
extern "C" void CopyTilesWithDefault(void *, s32, s32);
extern "C" void FillTilemapRange(void *, s32);
extern "C" s32 LoadAndRegisterPaletteFile(void *, const void *, s32);
extern "C" s32 LoadAndRegisterTextureFile(void *, const void *, s32);
extern "C" void CheckFileExistsWhenIdle(void *, s32);
extern "C" void AttachChildToVector_02010eb0(void *, void *);

extern "C" u8 target_021eda88[];
extern "C" s32 target_021a2c38;
extern "C" s32 target_021a2c78;
extern "C" const char *target_021ed2f8[];
extern "C" const char *SetLayerBlendAlpha[];
extern "C" const char *target_021ed314[];
extern "C" const char *target_021ed384[];
extern "C" const char *target_021ed1a8[];
extern "C" const char *target_021ed190[];
extern "C" const char *target_021ed208[];
extern "C" const char *target_021ed1f0[];
extern "C" const char *target_021ed238[];
extern "C" const char *SetStageLayerBlendLevel[];
extern "C" const char *StartSceneMotionTracks[];
extern "C" const char *DoNothing_021ed298[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_020ca010[];

typedef struct { u8 b[0x14]; } Res;
struct Self {
    u8 pad0[0x38];
    u8 obj38[0x422ec - 0x38];  /* 0x38 */
    s32 h0;                    /* 0x422ec */
    s32 h1;                    /* 0x422f0 */
    u8 r0[4];                  /* 0x422f4 */
    u8 r1[4];                  /* 0x422f8 */
    s32 h2;                    /* 0x422fc */
    s32 h3;                    /* 0x42300 */
    u8 r2[4];                  /* 0x42304 */
    u8 r3[4];                  /* 0x42308 */
    u8 grp[0x28];              /* 0x4230c */
    Res a[7];                  /* 0x42334 */
    Res b[9];                  /* 0x423c0 */
    Res c[14];                 /* 0x42474 */
    Res d0, d1, d2, d3;        /* 0x4258c */
    u8 pad1[0x43ce4 - 0x425dc];
    u8 obj43ce4[0x43e54 - 0x43ce4];
    s32 mode;      /* 0x43e54 */
    s32 kind;      /* 0x43e58 */
    u8 pad2[8];
    u8 f64, f65, f66;
};
#define MODE(t) ((t)->mode)
#define KIND(t) ((t)->kind)

extern "C" void Init(Self *self)
{
    char buf1[0x80];
    char buf2[0x80];
    s32 i;
    s32 sub;

    LoadTwoResources(target_021eda88);
    self->f64 = 0;
    self->f65 = 0;
    self->f66 = 1;
    switch (target_021a2c38) {
    case 2:
        sub = target_021a2c78;
        switch (sub) {
        case 6: case 15: case 19:
            MODE(self) = 3; break;
        case 7: case 16: case 20:
            MODE(self) = 4; break;
        case 8: case 17: case 21:
            MODE(self) = 5; break;
        default:
            MODE(self) = 2; break;
        }
        switch (sub) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            KIND(self) = 0; break;
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
            KIND(self) = 2; break;
        case 18: case 19: case 20: case 21:
            KIND(self) = 1; break;
        }
        break;
    case 3:
        MODE(self) = 1;
        self->f64 = 1;
        self->f66 = 0;
        break;
    case 8:
        self->f65 = 1;
        /* fallthrough */
    case 6:
    case 11:
        self->f66 = 0;
        /* fallthrough */
    default:
        MODE(self) = 0;
        self->f64 = 1;
        break;
    }

    for (i = 0; i < 7; i++) {
        sprintf(buf1, target_021ed2f8[i], SetLayerBlendAlpha[MODE(self)]);
        LoadScreenTilemap(&self->a[i], buf1, 0, 0);
    }
    for (i = 0; i < 9; i++) {
        sprintf(buf2, target_021ed314[i], SetLayerBlendAlpha[MODE(self)]);
        LoadScreenTilemap(&self->b[i], buf2, 0, 0);
    }
    for (i = 0; i < 14; i++) {
        LoadScreenTilemap(&self->c[i], target_021ed384[i], 0, 0);
    }
    InitCanvasSurface(self->grp, 1, 1);
    FillBufferRange(self->grp, 0);
    LoadScreenTilemap(&self->d0, target_021ed1a8[MODE(self)], 0, 0);
    LoadScreenTilemap(&self->d1, target_021ed190[MODE(self)], 0, 0);
    LoadScreenTilemap(&self->d2, target_021ed208[MODE(self)], 0, 0);
    LoadScreenTilemap(&self->d3, target_021ed1f0[MODE(self)], 0, 0);
    CopyTilesWithDefault(self->grp, 0x27, 0);
    FillTilemapRange(target_021a0b5c, 0);
    self->h0 = LoadAndRegisterPaletteFile(self->r0, target_021ed238[MODE(self)], 0);
    self->h1 = LoadAndRegisterTextureFile(self->r1, SetStageLayerBlendLevel[MODE(self)], 0);
    self->h2 = LoadAndRegisterPaletteFile(self->r2, StartSceneMotionTracks[MODE(self)], 0);
    self->h3 = LoadAndRegisterTextureFile(self->r3, DoNothing_021ed298[MODE(self)], 0);
    switch (KIND(self)) {
    case 2: CheckFileExistsWhenIdle(target_020ca010, 0x39); break;
    case 0: CheckFileExistsWhenIdle(target_020ca010, 0x3a); break;
    case 1: CheckFileExistsWhenIdle(target_020ca010, 0x3b); break;
    default: CheckFileExistsWhenIdle(target_020ca010, 0x39); break;
    }
    if (target_021a2c38 == 7)
        AttachChildToVector_02010eb0(self->obj38, self->obj43ce4);
}
