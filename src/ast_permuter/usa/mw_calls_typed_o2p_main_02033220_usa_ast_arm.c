/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneRecordWidget main_02033220_usa_ast
#define InitSoundHandle target_02005b54
#define ConstructPaletteResource target_02007930
#define ConstructArrayElements target_020b5f70
#define DestroySoundHandle target_02005b70
#define DestructWidgetParts_0203237c target_0203237c
#define ConstructMenuWidget target_02012a90
#define InitSceneSprite target_020322c4
#define InitWidgetArray target_0201683c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned short undefined2;
typedef unsigned int undefined4;

extern s32 DestroySoundHandle();
extern s32 DestructWidgetParts_0203237c();
extern u32 target_020c0ea0;
extern u32 target_020c0efc;
extern void * InitSoundHandle();
extern void * ConstructMenuWidget();
extern void * InitSceneSprite();
extern void ConstructPaletteResource();
extern void InitWidgetArray();
extern void ConstructArrayElements();

undefined *ConstructSceneRecordWidget(undefined *arg0)
{
  *((undefined4 *) arg0) = (u32) (&target_020c0efc);
  *((undefined4 *) (arg0 + 4)) = 0;
  *((undefined4 *) arg0) = (u32) (&target_020c0ea0);
  ConstructArrayElements((int) (arg0 + 0x18), 0xf, 0x118, InitSceneSprite, (u32) DestructWidgetParts_0203237c);
  ConstructPaletteResource(arg0 + 0x1080);
  ConstructPaletteResource(arg0 + 0x108c);
  ConstructArrayElements((int) (arg0 + 0x1098), 4, 8, InitSoundHandle, (u32) DestroySoundHandle);
  InitSoundHandle(arg0 + 0x10b8);
  InitSoundHandle(arg0 + 0x10c0);
  InitSoundHandle(arg0 + 0x10c8);
  InitSoundHandle(arg0 + 0x10d0);
  ConstructMenuWidget(arg0 + 0x10ec);
  InitWidgetArray(arg0 + 0x116c);
  *((undefined4 *) (arg0 + 0xc)) = 0x18;
  *((undefined4 *) (arg0 + 0x10)) = 0;
  *((undefined4 *) (arg0 + 0x14)) = 0;
  *((undefined4 *) (arg0 + 0x10d8)) = 0;
  *((undefined4 *) (arg0 + 0x10dc)) = 0;
  *((undefined4 *) (arg0 + 0x10e0)) = 0;
  arg0[0x10e4] = 0;
  *((undefined4 *) (arg0 + 0x1178)) = 0;
  *((undefined4 *) (arg0 + 0x117c)) = 0;
  *((undefined2 *) (arg0 + 0x1180)) = 0xbc;
  *((undefined2 *) (arg0 + 0x1182)) = 0xbd;
  arg0[0x1184] = 1;
  return arg0;
}

