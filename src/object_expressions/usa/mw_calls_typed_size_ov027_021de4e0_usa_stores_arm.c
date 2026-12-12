/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructOverlay27Scene ov027_021de4e0_usa_stores
#define ConstructArrayElements target_020b5f70_a5
#define ConstructMenuControlBaseB target_0200feb4_a1
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define InitSoundHandle target_02005b54_a1
#define DestroySoundHandle target_02005b70
#define ConstructFadeState target_020346c0_a1
#define ConstructListControl target_02011f90_a1
#define ConstructSceneBaseControls target_02035084_a2
#define ConstructResourceHandle target_0200138c_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined1;
typedef unsigned int undefined4;
extern s32 target_02005b54();
extern s32 InitSoundHandle(s32);
extern s32 DestroySoundHandle();
extern s32 ConstructMenuControlBaseB(s32);
extern s32 ConstructWidgetList_02011758();
extern s32 DestructWidget_02012898();
extern u32 * ConstructFadeState(u32 *);
extern u8 target_021e236c[];
extern u8 target_021e24fc[];
extern u8 target_021e255c[];
extern u8 target_021e25cc[];
extern void * ConstructListControl(void *);
extern void * ConstructSceneBaseControls(void *, void *);
extern void ConstructResourceHandle(u32);
extern void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructOverlay27Scene(void *arg0)

{
  int iVar1;
  int iVar2;
  
  ConstructResourceHandle((int)arg0 + 0xd1dc);
  ConstructSceneBaseControls(arg0,(void *)((u32)target_021e236c));
  *(undefined4 *)arg0 = ((u32)target_021e24fc);
  *(undefined4 *)((int)arg0 + 0xd1dc) = ((u32)target_021e25cc);
  *(undefined4 *)((int)arg0 + 0x38) = ((u32)target_021e255c);
  ConstructMenuControlBaseB((int)arg0 + 0x24d8);
  ConstructArrayElements((void *)((int)arg0 + 0x25b0),1,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0x2720);
  ConstructArrayElements((void *)((int)arg0 + 0x27f8),0x22,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0x58d8);
  ConstructArrayElements((void *)((int)arg0 + 0x59b0),0x18,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0x7c30);
  ConstructArrayElements((void *)((int)arg0 + 0x7d08),5,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0x8438);
  ConstructArrayElements((void *)((int)arg0 + 0x8510),5,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0x8c40);
  ConstructArrayElements((void *)((int)arg0 + 0x8d18),0x10,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0xa418);
  ConstructArrayElements((void *)((int)arg0 + 0xa4f0),2,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0xa7d0);
  ConstructArrayElements((void *)((int)arg0 + 0xa8a8),0x14,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB((int)arg0 + 0xc568);
  ConstructArrayElements((void *)((int)arg0 + 0xc640),7,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructListControl((void *)((int)arg0 + 0xd050));
  ConstructArrayElements((void *)((int)arg0 + 0xd12c),4,8,target_02005b54,DestroySoundHandle);
  InitSoundHandle((int)arg0 + 0xd14c);
  InitSoundHandle((int)arg0 + 0xd154);
  ConstructFadeState((uint *)((int)arg0 + 0xd1a4));
  *(undefined4 *)((int)arg0 + 0x24c8) = 0;
  *(undefined4 *)((int)arg0 + 0x24cc) = 0;
  *(undefined4 *)((int)arg0 + 0x24d0) = 0;
  *(undefined4 *)((int)arg0 + 0x24d4) = 0;
  *(undefined1 *)((int)arg0 + 0xd15c) = 0;
  *(undefined4 *)((int)arg0 + 0xd160) = 0xffffffff;
  *(undefined4 *)((int)arg0 + 0xd164) = 0xffffffff;
  *(undefined1 *)((int)arg0 + 0xd168) = 0;
  iVar1 = 0;
  do {
    *(undefined1 *)((int)arg0 + iVar1 + 0xd169) = 1;
    *(undefined4 *)((int)arg0 + iVar1 * 4 + 0xd170) = 0;
    ++iVar1;
  } while (iVar1 < 5);
  *(undefined4 *)((int)arg0 + 0xd1c0) = 0x1000;
  *(undefined4 *)((int)arg0 + 0xd1c4) = 0x1000;
  *(undefined4 *)((int)arg0 + 0xd1c8) = 0x1000;
  *(undefined4 *)((int)arg0 + 0xd1cc) = 0x1000;
  *(undefined4 *)((int)arg0 + 0xd1d0) = 0;
  *(undefined4 *)((int)arg0 + 0xd1d4) = 0;
  *(undefined4 *)((int)arg0 + 0xd1d8) = 0;
  *(undefined1 *)((int)arg0 + 0xd19c) = 0;
  return arg0;
}

