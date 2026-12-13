/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteTileOffsetForEngine main_020168f8_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define UploadSpriteTilesToVram target_020087c8
#define GetTileLayerVramOffset target_02016d7c
#define GetTileLayerMainVramOffset target_02016e48
#define GetTileLayerSubVramOffset target_02016ef8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 GetTileLayerVramOffset(void *);
s32 GetTileLayerMainVramOffset(void *);
s32 GetTileLayerSubVramOffset(void *);
void UploadSpriteTilesToVram(s32, s32, s32, s32, u32 *);

void GetSpriteTileOffsetForEngine(void *arg0) {
    u32 *outgoing_0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r6;
    void *temp_r1;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r1 = M2C_FIELD(arg0, void **, 0);
    if ((temp_r1 != NULL) && (M2C_FIELD(temp_r1, s32 *, 4) != 0)) {
        if ((M2C_FIELD(arg0, s32 *, 4) & 0x30) == 0x30) {
            temp_r6 = GetTileLayerMainVramOffset(arg0);
            temp_r0 = GetTileLayerSubVramOffset(arg0);
            temp_r3 = M2C_FIELD(arg0, void **, 0);
            outgoing_0 = 0;
            UploadSpriteTilesToVram((M2C_FIELD(arg0, s32 *, 4) & ~0x30) | 0x10, M2C_FIELD(temp_r3, s32 *, 4), temp_r6, M2C_FIELD(temp_r3, s32 *, 8), outgoing_0);
            temp_r3_2 = M2C_FIELD(arg0, void **, 0);
            outgoing_0 = 0;
            UploadSpriteTilesToVram((M2C_FIELD(arg0, s32 *, 4) & ~0x30) | 0x20, M2C_FIELD(temp_r3_2, s32 *, 4), temp_r0, M2C_FIELD(temp_r3_2, s32 *, 8), outgoing_0);
            return;
        }
        temp_r0_2 = GetTileLayerVramOffset(arg0);
        temp_r3_3 = M2C_FIELD(arg0, void **, 0);
        outgoing_0 = 0;
        UploadSpriteTilesToVram(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(temp_r3_3, s32 *, 4), temp_r0_2, M2C_FIELD(temp_r3_3, s32 *, 8), outgoing_0);
    }
}

