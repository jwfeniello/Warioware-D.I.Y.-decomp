/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitVectorNode_02001e58 main_02001e58_usa_context
#define DestroyVectorStorage_02001ea0 target_02001ea0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DestroyVectorStorage_02001ea0();

void ** InitVectorNode_02001e58(void **arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    DestroyVectorStorage_02001ea0(arg0);
    return arg0;
}

