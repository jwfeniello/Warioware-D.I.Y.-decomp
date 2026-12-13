/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStaticArray7x12 main_02007da8_usa_m2c
#define LoadPaletteResource main_020079ec_usa_m2c
#define GetSpriteShapeSizeIndex main_02007eb0_usa_m2c
#define LoadBgPaletteSlot main_020085c0_usa_m2c
#define FlushCopyGraphicsTiles main_020086d8_usa_m2c
#define LoadObjPaletteSlot main_020086c4_usa_m2c
#define FlushAndDmaCopy target_02002b00
#define gDmaQueue target_020c88a4
#define GetGraphicsTileBase target_02008ac0
#define DmaCopyGraphicsTiles_020084d0 target_020084d0
#define SendGraphicsTilesToCard target_020085d4
#define Fill16 target_020954c8
#define ConstructArrayElements target_020b5f70
#define DestructPaletteResource target_0200794c
#define ConstructPaletteResource target_02007930
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 FlushAndDmaCopy();
 DmaCopyGraphicsTiles_020084d0();
 SendGraphicsTilesToCard();
 Fill16();
 ConstructArrayElements();
M2C_UNK ** DestructPaletteResource();
extern M2C_UNK gDmaQueue;
s32 GetGraphicsTileBase();
void ConstructPaletteResource();

s32 ConstructStaticArray7x12(s32 arg0) {
    ConstructArrayElements(arg0, 7, 0xC, ConstructPaletteResource, DestructPaletteResource);
    return arg0;
}

void LoadPaletteResource(void *arg0, s32 arg1) {
    Fill16(arg1, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, u16 *, 8));
}

s32 GetSpriteShapeSizeIndex(s32 arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 var_r2;

    temp_r1 = arg0 & 0x30;
    var_r2 = 0;
    switch (temp_r1) {
    case 16:
        temp_r0 = arg0 & 0xC;
        switch (temp_r0) {
        case 4:
            break;
        case 8:
            var_r2 = 1;
            break;
        }
        break;
    case 32:
        temp_r0_2 = arg0 & 0xC;
        switch (temp_r0_2) {
        case 8:
            var_r2 = 3;
            break;
        case 4:
            var_r2 = 2;
            break;
        }
        break;
    }
    return var_r2;
}

void LoadBgPaletteSlot(s32 arg0, s32 arg1) {
    DmaCopyGraphicsTiles_020084d0(arg0, arg1 << 5, 0x20);
}

void FlushCopyGraphicsTiles(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 == 0) {
        return;
    }
    if (arg0 & 0x10) {
        if (arg0 & 4) {
            FlushAndDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x28), arg3, 1);
        }
        if (arg0 & 8) {
            FlushAndDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x24), arg3, 1);
        }
    }
    if (!(arg0 & 0x20)) {
        return;
    }
    if (arg0 & 4) {
        FlushAndDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x18), arg3, 1);
    }
    if (!(arg0 & 8)) {
        return;
    }
    FlushAndDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x14), arg3, 1);
}

void LoadObjPaletteSlot(s32 arg0, s32 arg1) {
    SendGraphicsTilesToCard(arg0, arg1 << 5, 0x20);
}

