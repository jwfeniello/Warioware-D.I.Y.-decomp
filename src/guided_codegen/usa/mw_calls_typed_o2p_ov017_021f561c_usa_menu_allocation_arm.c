/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadObjectFrameIntoCanvas ov017_021f561c_usa_menu_allocation
#define CopyCanvasLayerBuffer target_02012c1c_a2
#define LoadFile target_02001304_a2
#define LoadTwoResources target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
#define ClearAndInitRecord_0202e7c0 target_0202e7c0_a1
#define GetObjectFrameTiles_02031498 target_02031498_a4
#define DestructImageBuffer target_01ff81fc_a1
#define ConstructImageBuffer target_01ff81c4_a1
#define InitCanvasSurface target_01ff82f0_a3
#define ReleaseImageBuffer target_01ff8364_a1
#define CopySurfacePixelRegion target_01ff84c8_a8
#define WritePackedTileRegion target_01ff8bc4_a2
#define AllocWithFlags target_02002730_a2
#define DoNothing_0200283c target_0200283c_a1
#define LoadAndValidateSaveRecord target_0202d79c_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef unsigned int uint;
typedef unsigned char uchar;
typedef int bool;
struct Data_ConstructImageBuffer_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_DestructImageBuffer_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_InitCanvasSurface_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_ReleaseImageBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_WritePackedTileRegion_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u8 padding_10[4];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};
struct Data_CopyCanvasLayerBuffer_arg1 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
};
struct Data_CopyCanvasLayerBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 padding_2c[56];
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
};
struct Data_LoadAndValidateSaveRecord_arg0 {
    u16 field_0;
    u16 field_2;
    u32 field_4;
    u8 padding_8[8];
    u32 field_10;
    u32 field_14;
    u8 padding_18[140];
    u8 field_a4;
    u8 padding_a5[91];
    u8 field_100;
    u8 field_101;
    u8 field_102;
    u8 padding_103[3];
    u8 field_106;
};
struct Data_func_ov017_021f561c_arg0_field23e58 {
    u16 field_0;
    u16 field_2;
    u32 field_4;
    u8 padding_8[8];
    u32 field_10;
    u32 field_14;
    u8 padding_18[140];
    u8 field_a4;
    u8 padding_a5[91];
    u8 field_100;
    u8 field_101;
    u8 field_102;
    u8 padding_103[3];
    u8 field_106;
};
struct Data_func_ov017_021f561c_arg0 {
    u8 padding_0[118160];
    u32 field_1cd90;
    u8 padding_1cd94[2992];
    u32 field_1d944;
    u32 field_1d948;
    u32 field_1d94c;
    u32 field_1d950;
    u16 field_1d954;
    u8 padding_1d956[2];
    u32 field_1d958;
    u32 field_1d95c;
    u32 field_1d960;
    u32 field_1d964;
    u32 field_1d968;
    u8 padding_1d96c[56];
    u32 field_1d9a4;
    u32 field_1d9a8;
    u32 field_1d9ac;
    u32 field_1d9b0;
    u8 padding_1d9b4[25764];
    struct Data_func_ov017_021f561c_arg0_field23e58 * field_23e58;
};
extern M2C_UNK * CopyCanvasLayerBuffer(struct Data_CopyCanvasLayerBuffer_arg0 *, struct Data_CopyCanvasLayerBuffer_arg1 *);
extern s32 LoadFile(s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 ClearAndInitRecord_0202e7c0(s32);
extern s32 GetObjectFrameTiles_02031498(s32, u32, u32, s32);
extern u8 target_021a2b8c[];
extern u8 target_021a2bc0[];
extern u8 target_021a2bc4[];
extern u8 target_021a2c84[];
extern u8 target_021a2c88[];
extern u8 target_02205520[];
extern void * DestructImageBuffer(struct Data_DestructImageBuffer_arg0 *);
extern void ConstructImageBuffer(struct Data_ConstructImageBuffer_arg0 *);
extern void InitCanvasSurface(struct Data_InitCanvasSurface_arg0 *, s32, u32);
extern void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern void CopySurfacePixelRegion(void *, s32, s32, u32, u32, void *, s32, s32);
extern void WritePackedTileRegion(struct Data_WritePackedTileRegion_arg0 *, u8 *);
extern void *AllocWithFlags(u32, s32);
extern void DoNothing_0200283c(void *);
extern void LoadAndValidateSaveRecord(struct Data_LoadAndValidateSaveRecord_arg0 *, s32, s32);

extern unsigned char target_020c88a0[];

void LoadObjectFrameIntoCanvas(struct Data_func_ov017_021f561c_arg0 *arg0,int arg1,int arg2,int arg3,uint arg4)

{
  struct Data_func_ov017_021f561c_arg0_field23e58 *arg0_00;
  uchar *arg1_00;
  int iVar1;
  struct Data_ConstructImageBuffer_arg0 DStack_40;
  
  LoadTwoResources(((u32)target_02205520));
  DoNothing_0200283c(target_020c88a0);
  if (arg0->field_23e58 != (struct Data_func_ov017_021f561c_arg0_field23e58 *)0x0) {
    FreeHeapLocked((int)arg0->field_23e58);
    arg0->field_23e58 = (struct Data_func_ov017_021f561c_arg0_field23e58 *)0x0;
  }
  arg0_00 = AllocWithFlags(0x10000,1);
  arg0->field_23e58 = arg0_00;
  ClearAndInitRecord_0202e7c0((int)arg0_00);
  LoadFile(arg1,(int)arg0->field_23e58);
  LoadAndValidateSaveRecord((struct Data_LoadAndValidateSaveRecord_arg0 *)arg0->field_23e58,0,0);
  iVar1 = 0;
  do {
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *)(arg0->padding_1cd94 + iVar1 * 0x80 + 0xbac));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  ConstructImageBuffer(&DStack_40);
  iVar1 = (arg0->field_1cd90 + 1) * 2;
  InitCanvasSurface((struct Data_InitCanvasSurface_arg0 *)&DStack_40,iVar1,iVar1);
  arg1_00 = (uchar *)GetObjectFrameTiles_02031498((int)arg0->field_23e58,arg2,arg3,arg4);
  WritePackedTileRegion((struct Data_WritePackedTileRegion_arg0 *)&DStack_40,arg1_00);
  CopyCanvasLayerBuffer((struct Data_CopyCanvasLayerBuffer_arg0 *)(arg0->padding_1cd94 + 0xbac),
                (struct Data_CopyCanvasLayerBuffer_arg1 *)(arg0->padding_1cd94 + (*(s32 *)target_021a2c88) * 0x100 + 0xac));
  CopySurfacePixelRegion(arg0->padding_1cd94 + 0xbac,0,0,(*(s32 *)target_021a2c84) << 3,(*(s32 *)target_021a2bc0) << 3,&DStack_40,
                (*(s32 *)target_021a2bc4) << 3,(*(s32 *)target_021a2b8c) << 3);
  DestructImageBuffer((struct Data_DestructImageBuffer_arg0 *)&DStack_40);
  return;
}
