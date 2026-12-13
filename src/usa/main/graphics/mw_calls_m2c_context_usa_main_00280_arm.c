/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneLayerParams main_02008ddc_usa_context
#define AllocateTileBuffer target_02008d08
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 AllocateTileBuffer();

void SetSceneLayerParams(void *arg0, s16 arg1, s32 arg2) {
    M2C_FIELD(arg0, s16 *, 0xE) = (s16) arg2;
    AllocateTileBuffer(arg0, (u32) arg1);
}

