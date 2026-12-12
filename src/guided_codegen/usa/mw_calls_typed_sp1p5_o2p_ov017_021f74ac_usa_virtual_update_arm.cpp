/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateGraphicsEditorScene ov017_021f74ac_usa_virtual_update
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define UpdateSceneLayerScroll target_02038cf0
#define ScrollAndSetFlag target_02038d58
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
#define UpdatePaletteScrollAnimation target_020378f8
#define GetSpriteTileNumber target_0200aa84
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
extern "C" {
void UpdateSceneLayerScroll(void);
void ScrollAndSetFlag(void *);
void UpdateScrollWithSpeedButton(void *);
void ScrollBackgroundStep(void *);
void UpdatePaletteScrollAnimation(void *,int,int);
int GetSpriteTileNumber(void *);
void QueueCanvasToVramDmaCopy(void *,int,int,int,int);
void IncrementCounter(void *,int);
}

struct Component { virtual int entry0(); virtual int entry1(); virtual int entry2(); virtual int update(int); };

extern "C" void UpdateGraphicsEditorScene(u8 *self) {
 UpdateSceneLayerScroll();
 int offset = (*(int **)self)[-3];
 ((Component *)(self+0x38))->update(*(int *)(self+offset+28));
 if (((u32)(self[0x8a48] << 28) >> 31) != 0) ScrollAndSetFlag(self);
 else UpdateScrollWithSpeedButton(self);
 ScrollBackgroundStep(self);
 offset = (*(int **)self)[-3];
 UpdatePaletteScrollAnimation(self,32,*(int *)(self+offset+28));
 int angle = GetSpriteTileNumber(self+0xbbe0) << 7;
 offset = (*(int **)self)[-3];
 int value = *(int *)(self+offset+32);
 u32 phase = (u32)((value / 4) << 28) >> 18;
 QueueCanvasToVramDmaCopy(self+0x25a0,56,phase,angle,1024);
 QueueCanvasToVramDmaCopy(self+0x25a0,56,phase,angle+1024,1024);
 IncrementCounter(self,0);
}
