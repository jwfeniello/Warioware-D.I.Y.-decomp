/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetlist_taskVBlank ov030_022370e0_usa_ast
#define FX_DivS32 target_0208f7e8
#define FX_ModS32 target_0208f824
#define scenesetlist_taskVBlank_data_0224ec94 target_0224ec94
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int FX_DivS32();
extern int FX_ModS32();
extern u8 scenesetlist_taskVBlank_data_0224ec94[];
extern u8 target_0225574c[];

void scenesetlist_taskVBlank()
{
  int v0;
  int v1;
  int v2;
  int v3;
  if ((*(((u8 *) (*((u32 *) (target_0225574c + 0x8)))) + 68)) != 0)
  {
    v0 = FX_DivS32((unsigned short) (*((u16 *) (target_0225574c + 0x4))), 29);
    v1 = FX_ModS32((unsigned short) (*((u16 *) (target_0225574c + 0x4))), 29);
    v2 = v1 - 51;
    v2 = (v2 << 16) & 0x1FF0000;
    v3 = (v1 - 51) + ((u8 *) scenesetlist_taskVBlank_data_0224ec94)[v0];
    *((volatile u32 *) 0x4000010u) = v2;
    *((volatile u32 *) 0x4000018u) = (v3 << 16) & 0x1FF0000;
    *(((u8 *) (*((u32 *) (target_0225574c + 0x8)))) + 68) = 0;
  }
}

