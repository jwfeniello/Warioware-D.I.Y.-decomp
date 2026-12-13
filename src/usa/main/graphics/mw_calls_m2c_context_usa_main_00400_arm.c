/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitVectorNode_0200dc38 main_0200dc38_usa_context
#define DestroyVectorStorage_0200dc54 target_0200dc54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DestroyVectorStorage_0200dc54();

u32 * InitVectorNode_0200dc38(u32 *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    DestroyVectorStorage_0200dc54(arg0);
    return arg0;
}

