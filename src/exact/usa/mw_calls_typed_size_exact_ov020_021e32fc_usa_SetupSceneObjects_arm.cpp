/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupSceneObjects ov020_021e32fc_usa_SetupSceneObjects
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimParams target_020118bc
#define LoadPaletteResourceAt target_02007a24
#define SetSceneLayerParams target_02008ddc
#define LoadObjPaletteSlot target_020086c4
#define SetSpriteAnimationIndex target_0200aa2c
#define FillTilemapRange target_02008e20
#define SetupBgWithResource target_02008fc8
#define AttachSpriteWidgetToVector target_020114b0
#define CallWithStoredByte_021e7a94 target_021e7a94
#define CopyTilesWithDefault target_01ff87cc
#define CopyBufferRange target_01ff87e8
#define SetWidgetSpritePriority target_0200a90c
#define SetWidgetListVisibility target_020116a4
#define SelectNextRoundEntry target_021e4e28
#define SetSceneTimerFields target_021e089c
#define StartSceneRound target_021e3cc0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define FP(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define F16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define FU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
struct VObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void Reset();
};
struct SceneA { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39(); virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43(); virtual void a44(); virtual void a45(); virtual void Update(); u8 pad[0x34]; };
struct SceneB { u8 b; };
struct SceneAB : SceneA, SceneB {};
#define OWNER(self) ((u8 *)static_cast<SceneB *>((SceneAB *)(self)))
#define SET_MODE9(p, o) (FU16(p, o) = (u16)((FU16(p, o) & ~0xf000) | 0x9000))
#define VSLOT(obj, off) (*(void **)(*(u8 **)(obj) + (off)))
#define VCALL0(obj, off) (((VObj *)(obj))->Reset())

typedef void (*VFn1)(u8 *);
struct Ent { u8 pad0[0x58]; u8 *owner; u8 pad5c[0x60]; u8 idx; u8 padbd[0x170-0xbd]; };

extern "C" {
extern s32 target_021a2c44;
extern u32 target_021a2c38;
extern u32 target_021a2c80;
extern s32 target_020c0b70;
extern u8 target_020c94f4[];
extern u8 target_020bfc00[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a78[];
extern u8 target_021a0a84[];
extern u8 target_021a0a90[];
extern u8 target_021a0ad0[];
extern u8 target_021a0af8[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021e77e0[];
extern u8 CallWithStoredByte_021e7a94[];
extern u8 target_021e790c[];
void LoadPaletteResourceAt(u8 *, s32, u8 *);
void CopyTilesWithDefault(u8 *, s32, s32);
void CopyBufferRange(u8 *, s32, s32, s32);
void SetSceneLayerParams(u8 *, s32, s32);
void FillTilemapRange(u8 *, s32);
void SetupBgWithResource(u8 *, s32, u8 *, s32, s32);
void LoadObjPaletteSlot(s32, s32);
int AttachChildToVector_02010eb0(u8 *, u8 *);
void SetSpriteAnimParams(u8 *, s32, s32, s32);
void SetSpriteAnimationIndex(u8 *, s32);
void SetWidgetSpritePriority(u8 *);
void SetControlVisibility(u8 *, s32);
void SetWidgetListVisibility(u8 *, s32);
void AttachSpriteWidgetToVector(u8 *, u8 *, u8 *, s32, u8 *, s32, s32, s32);
void SelectNextRoundEntry(u8 *);
void SetSceneTimerFields(u8 *, s32);
void StartSceneRound(u8 *);
}

#define PLACE(self, obj, x, y) \
    F16(self, (obj) + 0x14) = (x); \
    F16(self, (obj) + 0x16) = (y); \
    AttachChildToVector_02010eb0((self) + 0x6c84, (self) + (obj))

struct Pos { s32 v[2]; };
struct Scene {
    u8 pad0[0x24d0];
    s32 i_24d0;
    s32 i_24d4;
    u8 pad24d8[0x8];
    s32 i_24e0;
    s32 i_24e4;
    u8 pad24e8[0x274];
    u8 * p_275c;
    u8 pad2760[0x90];
    s16 h_27f0;
    s16 h_27f2;
    u8 pad27f4[0xdc];
    s32 i_28d0;
    u8 pad28d4[0x6c];
    u16 uh_2940;
    u8 pad2942[0x1e];
    s16 h_2960;
    s16 h_2962;
    u8 pad2964[0x14c];
    u16 uh_2ab0;
    u8 pad2ab2[0x1e];
    s16 h_2ad0;
    s16 h_2ad2;
    u8 pad2ad4[0x40];
    u8 * p_2b14;
    Pos pos_2b18;
    u8 pad2b20[0x7b];
    u8 b_2b9b_0 : 1;
    u8 b_2b9b_r : 7;
    u8 pad2b9c[0x84];
    u16 uh_2c20;
    u8 pad2c22[0x62];
    u8 * p_2c84;
    u8 pad2c88[0x7c];
    Ent ents[0x28];
    u8 pad6684[0x25c];
    s16 h_68e0;
    u8 pad68e2[0x322];
    u8 * p_6c04;
    u8 pad6c08[0xd4];
    u8 * p_6cdc;
    u8 pad6ce0[0x5cd8];
    s16 h_c9b8;
    s16 h_c9ba;
    u8 padc9bc[0xd8];
    s16 h_ca94;
    s16 h_ca96;
    u8 padca98[0xd8];
    s16 h_cb70;
    s16 h_cb72;
    u8 padcb74[0xc0];
    s32 i_cc34;
    u8 padcc38[0x14];
    s16 h_cc4c;
    s16 h_cc4e;
    u8 padcc50[0xc0];
    s32 i_cd10;
    u8 padcd14[0x14];
    s16 h_cd28;
    s16 h_cd2a;
    u8 padcd2c[0xd8];
    s16 h_ce04;
    s16 h_ce06;
    u8 padce08[0xd8];
    s16 h_cee0;
    s16 h_cee2;
    u8 padcee4[0xd8];
    s16 h_cfbc;
    s16 h_cfbe;
    u8 padcfc0[0xc0];
    s32 i_d080;
    u8 padd084[0x14];
    s16 h_d098;
    s16 h_d09a;
    u8 padd09c[0xd8];
    s16 h_d174;
    s16 h_d176;
    u8 padd178[0xd8];
    s16 h_d250;
    s16 h_d252;
    u8 padd254[0xd8];
    s16 h_d32c;
    s16 h_d32e;
    u8 padd330[0xc0];
    s32 i_d3f0;
    u8 padd3f4[0x14];
    s16 h_d408;
    s16 h_d40a;
    u8 padd40c[0x2];
    s16 h_d40e;
    s16 h_d410;
    u8 padd412[0x3a];
    u8 * p_d44c;
    u8 padd450[0x10];
    Pos pos_d460;
    u8 padd468[0xf0];
    u16 uh_d558;
    u8 padd55a[0x2b];
    u8 b_d585_0 : 1;
    u8 b_d585_r : 7;
    u8 padd586[0x36];
    u8 * p_d5bc;
    u8 padd5c0[0x33c34];
    s32 i_411f4;
    u8 pad411f8[0x10];
    u8 b_41208;
};
extern "C" void SetupSceneObjects(u8 *self) {
    s32 i;
    Scene *S = (Scene *)self;
    u8 *g = target_020c94f4;

    S->i_411f4 = target_021a2c44;
    S->b_41208 = 0;
    F32(g, 0x10) = 0x1d;
    F32(g, 0x138) = 0x1d;
    F32(g, 0x64) = 0;
    F32(g, 0x18c) = 0;
    F32(g, 0x6c) = 0;
    F32(g, 0x194) = 0;
    F32(g, 0x48) = 4;
    F32(g, 0x170) = 4;
    F32(g, 0x60) = 6;
    F32(g, 0x188) = 6;
    F32(g, 0xb4) = 0;
    F32(g, 0xb8) = 0;
    F32(g, 0x1dc) = 0;
    F32(g, 0x1e0) = 0;
    F32(g, 0xc4) = 0;
    F32(g, 0xc8) = 0;
    F32(g, 0x1ec) = 0;
    F32(g, 0x1f0) = 0;
    LoadPaletteResourceAt(target_021a0a6c, 0x120, self + 0x25a8);
    LoadPaletteResourceAt(target_021a0a84, 0x120, self + 0x25a8);
    LoadPaletteResourceAt(target_021a0a78, 0x120, self + 0x25b4);
    LoadPaletteResourceAt(target_021a0a90, 0x120, self + 0x25b4);
    if (target_021a2c38 == 2 || target_021a2c38 == 10) {
        switch (target_021a2c80) {
        case 0: case 1: case 2: case 3: case 4:
            CopyTilesWithDefault(self + 0x2558, 0x34, 0);
            break;
        }
    }
    CopyBufferRange(self + 0x2580, 0x18, 0, 0x10000);
    SetSceneLayerParams(target_021a0ad0, 1, 0);
    SetSceneLayerParams(target_021a0af8, 1, 0);
    SetSceneLayerParams(target_021a0b20, 1, 0);
    SetSceneLayerParams(target_021a0b48, 1, 0);
    SetupBgWithResource(target_021a0ad0, 0, self + 0x2618, 0x780, 0x600);
    SetupBgWithResource(target_021a0b20, 0, self + 0x2618, 0x180, 0x600);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b48, 0);
    F8(target_021a0ad0, 0x10) = 1;
    F8(target_021a0ad0, 0x38) = 1;
    F8(target_021a0ad0, 0x4c) = 1;
    F8(target_021a0ad0, 0x60) = 1;
    F8(target_021a0ad0, 0x88) = 1;
    F8(target_021a0ad0, 0x9c) = 1;
    *(u16 *)FP(target_021a0a6c, 4) = 0;
    *(u16 *)FP(target_021a0a6c, 0x1c) = 0;
    LoadObjPaletteSlot(0x16, 0);
    LoadObjPaletteSlot(0x17, 0);
    LoadObjPaletteSlot(0x26, 0);
    LoadObjPaletteSlot(0x27, 0);
    VCALL0(self + 0x2704, 0x24);
    VCALL0(self + 0x6684, 0x24);
    VCALL0(self + 0x6bac, 0x24);
    VCALL0(self + 0x6c84, 0x24);
    VCALL0(self + 0x2c2c, 0x24);
    VCALL0(self + 0x262c, 0x24);
    S->p_275c = OWNER(self);
    for (s32 i = 14; i >= 0; i--)
        AttachChildToVector_02010eb0(self + 0x2704, self + 0x3f83c + i * 0x118);
    AttachChildToVector_02010eb0(self + 0x2704, self + 0x27dc);
    AttachChildToVector_02010eb0(self + 0x2704, self + 0x294c);
    AttachChildToVector_02010eb0(self + 0x2704, self + 0x2abc);

    SetSpriteAnimParams(self + 0x27dc, S->i_24d0, S->i_24d4, 0x200);
    S->h_27f0 = 0x80;
    S->h_27f2 = 0xc0;
    S->uh_2940 = (u16)((S->uh_2940 & ~0xf000) | 0x9000);
    S->i_28d0 = 0;

    SetSpriteAnimParams(self + 0x294c, S->i_24d0, S->i_24d4, 0x200);
    SetSpriteAnimationIndex(self + 0x2a14, 3);
    S->uh_2ab0 = (u16)((S->uh_2ab0 & ~0xf000) | 0x9000);
    S->h_2960 = 0x10;
    S->h_2962 = 0x9a;
    SetControlVisibility(self + 0x294c, 0);

    SetSpriteAnimParams(self + 0x2abc, S->i_24e0, S->i_24e4, 0x280);
    SetSpriteAnimationIndex(self + 0x2b84, 1);
    S->b_2b9b_0 = 1;
    SetWidgetSpritePriority(self + 0x2b84);
    S->uh_2c20 = (u16)((S->uh_2c20 & ~0xf000) | 0x9000);
    S->h_2ad0 = 0x80;
    S->h_2ad2 = 0x60;

    S->p_2b14 = OWNER(self);
    S->pos_2b18 = *(Pos *)target_020bfc00;
    for (i = 0; i < 0x28; i++) {
        SetSpriteAnimParams((u8 *)&S->ents[i], S->i_24d0, S->i_24d4, 0x200);
        SetSpriteAnimationIndex((u8 *)&S->ents[i] + 0xc8, 0xf);
        SET_MODE9(&S->ents[i], 0x164);
        S->ents[i].idx = (u8)i;
        S->ents[i].owner = OWNER(self);
        AttachChildToVector_02010eb0(self + 0x2c2c, (u8 *)&S->ents[i]);
    }
    S->p_2c84 = OWNER(self);
    SetWidgetListVisibility(self + 0x2c2c, 0);

    SetSpriteAnimParams(self + 0xd3f4, S->i_24d0, S->i_24d4, 0x200);
    SetSpriteAnimationIndex(self + 0xd4bc, 0xd);
    S->uh_d558 = (u16)((S->uh_d558 & ~0xf000) | 0x9000);
    S->h_d408 = 0xe3;
    S->h_d40a = 0xe;
    S->h_d40e = 0x18;
    S->h_d410 = 8;
    S->p_d44c = OWNER(self);
    Pos t = *(Pos *)(target_021e77e0 + 0xb8);
    t.v[1] -= 0x70;
    S->pos_d460 = t;
    SetControlVisibility(self + 0xd3f4, 0);

    AttachSpriteWidgetToVector(self + 0x6684, self + 0x675c, CallWithStoredByte_021e7a94, 3, OWNER(self),
                    S->i_24d0, S->i_24d4, 0x200);
    AttachSpriteWidgetToVector(self + 0x6c84, self + 0x6d5c, target_021e790c, 2, OWNER(self),
                    S->i_24d0, S->i_24d4, 0x200);
    if (target_021a2c38 == 10) {
        SetControlVisibility(self + 0x6a3c, 0);
        S->h_68e0 = 0x80;
    }
    SetControlVisibility(self + 0x6bac, 0);
    S->p_6c04 = OWNER(self);
    for (i = 0; i < 3; i++)
        SET_MODE9(self + 0x675c + i * 0x170, 0x164);
    for (i = 0; i < 2; i++)
        SET_MODE9(self + 0x6d5c + i * 0x170, 0x164);
    SetControlVisibility(self + 0x6684, 0);
    SetControlVisibility(self + 0x6c84, 0);
    S->p_6cdc = OWNER(self);

    S->h_c9b8 = 8;
    S->h_c9ba = 0x18;
    S->h_ca94 = 0xf8;
    S->h_ca96 = 0xb0;
    S->i_cd10 = 1;
    S->h_cc4c = 0x80;
    S->h_cc4e = 0x38;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xcc38);
    S->h_cfbc = 0x8f;
    S->h_cfbe = 0x6e;
    S->i_d080 = 1;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xcfa8);
    S->h_d32c = 0x90;
    S->h_d32e = 0x6f;
    S->i_d3f0 = 1;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xd318);
    S->i_cc34 = 1;
    S->h_cb70 = 0x80;
    S->h_cb72 = 0x1e;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xcb5c);
    S->h_cd28 = 0x80;
    S->h_cd2a = 0x50;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xcd14);
    S->h_ce04 = 0x80;
    S->h_ce06 = 0x6e;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xcdf0);
    S->h_cee0 = 0x80;
    S->h_cee2 = 0x8c;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xcecc);
    S->h_d098 = 0x94;
    S->h_d09a = 0x51;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xd084);
    S->h_d174 = 0x94;
    S->h_d176 = 0x6f;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xd160);
    S->h_d250 = 0x94;
    S->h_d252 = 0x8d;
    AttachChildToVector_02010eb0(self + 0x6c84, self + 0xd23c);

    S->p_d5bc = OWNER(self);
    S->b_d585_0 = 1;
    SelectNextRoundEntry(self + 0x409ac);
    SetSceneTimerFields(self + 0xd640, target_020c0b70);
    ((SceneAB *)self)->Update();
    StartSceneRound(self);
}
