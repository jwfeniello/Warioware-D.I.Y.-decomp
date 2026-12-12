/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyEditorRecordToSlot ov019_021fd4e8_usa_linear_blocks
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021cb850[];
extern void MemCopyAsm(void *, u32, u32);

void CopyEditorRecordToSlot(void * arg0) {
    u32 value0 = *(u32 *)(((u32)target_021cb850));
    u32 value1 = *(u32 *)((((u32)arg0) + 0x2b768));
    u32 value2 = *(u32 *)((((u32)arg0) + 0x2b76c));
    MemCopyAsm((void *)(((value2 * 0x78u) + ((value1 * 0x2d0u) + (value0 + 0xbb89)))), (((u32)arg0) + 0x2b770), 0x78u);
    u32 value3 = *(u32 *)(((u32)target_021cb850));
    u32 value4 = *(u32 *)((((u32)arg0) + 0x2b76c));
    MemCopyAsm((void *)(((value4 * 6) + (value3 + 0xe5b9))), (((u32)arg0) + 0x2b848), 6);
}

