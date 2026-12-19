/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterStudio ov003_021de758_usa_call
#define StartSceneBase target_0203566c
#define SetUpStudioScene target_021de7e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int StartSceneBase();
extern int SetUpStudioScene();

int  EnterStudio(int a1)
{
  *(u32 *)0x21a2cbcu = 0;
  StartSceneBase();
  return SetUpStudioScene(a1);
}
