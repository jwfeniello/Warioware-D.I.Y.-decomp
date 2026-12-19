/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructTitleCaption ov000_021de4e0_usa_call
#define SetSpritePosition_021e0834 ov000_021e0834_usa
#define ConstructDisplayContainer target_0200fe84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ConstructDisplayContainer();

u32 * ConstructTitleCaption(u32 *a1)
{
  ConstructDisplayContainer();
  *a1 = 0x20c07b4u;
  a1[54] = 0;
  return a1;
}

void SetSpritePosition_021e0834(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}
