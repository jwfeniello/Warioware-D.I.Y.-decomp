/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScenePaletteData main_02007bac_usa_related_routine
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
#define MemCopy32 target_020955c4
#define AllocDynamicBuffer target_02007994
#define AllocWithFlags target_02002730
#define LoadPaletteData target_02007a08_a5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK FreeHeapLocked();
M2C_UNK FindBlockPLTTAndInit();
M2C_UNK MemCopy32();
extern s32 AllocDynamicBuffer();
s32 AllocWithFlags();

extern void LoadPaletteData(void *,int,int,int,unsigned);

u32 LoadScenePaletteData(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 limit) {
    void *sp0;
    s32 temp_r0;
    s32 temp_r7_2;
    u32 temp_r7;

    temp_r7_2 = M2C_FIELD(arg1, s32 *, 8);
    temp_r0 = AllocWithFlags(temp_r7_2, 0);
    MemCopy32(arg1, temp_r0, temp_r7_2);
    sp0 = NULL;
    FindBlockPLTTAndInit(temp_r0, &sp0);
    temp_r7 = M2C_FIELD(sp0, u32 *, 8);
    if (limit > temp_r7) limit=temp_r7;
    if (M2C_FIELD(arg0, s32 *, 4) == 0) {
        AllocDynamicBuffer(arg0, limit >> 1);
    }
    LoadPaletteData(arg0,arg2,M2C_FIELD(sp0, s32 *, 0xC),arg3,limit);
    if (temp_r0 != 0) {
        FreeHeapLocked(temp_r0);
    }
    return limit;
}
