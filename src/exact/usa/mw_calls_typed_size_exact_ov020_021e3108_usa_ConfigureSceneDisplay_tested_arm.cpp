/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneDisplay ov020_021e3108_usa_ConfigureSceneDisplay
#define SetupBgWithResource target_02008fc8
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define CopyTilesWithDefault target_01ff87cc
#define ResetScenePosition target_021e32a8
/* NAMES END */

#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;struct Resource{int unknown;unsigned short *data;int tail;};struct Layer{u8 pad[16];int flags,mode;u8 tail[0x128-24];};extern "C"{extern int target_021a2c38;extern Layer target_020c94f4[2];extern Resource target_021a0a6c[];extern u8 target_021a0ad0[],target_021a0b20[];int GetSpriteShapeSizeIndex(int);int SetSceneLayerParams(u8*,int,int);void CopyTilesWithDefault(u8*,int,int),FillTilemapRange(u8*,int),SetupBgWithResource(u8*,int,u8*,int,int),ResetScenePosition(u8*);}
extern "C" void ConfigureSceneDisplay(u8 *self){if(target_021a2c38==2||target_021a2c38==10){*(int*)(self+0x411e4)=0;*(int*)(self+0x411e8)=0;{ScenePoint p={target_021e77e0.positions[25].x,target_021e77e0.positions[25].y-112};*(ScenePoint*)(self+0x2760)=p;}target_020c94f4[0].mode=2;target_020c94f4[1].mode=2;target_020c94f4[0].flags=17;target_020c94f4[1].flags=17;{Resource *r=&target_021a0a6c[GetSpriteShapeSizeIndex(20)];*r->data=0;}{Resource *r=&target_021a0a6c[GetSpriteShapeSizeIndex(36)];*r->data=0;}SetSceneLayerParams(target_021a0ad0,2,0);SetSceneLayerParams(target_021a0b20,2,0);CopyTilesWithDefault(self+0x2558,52,0);FillTilemapRange(target_021a0ad0,0);FillTilemapRange(target_021a0b20,0);SetupBgWithResource(target_021a0ad0,0,self+0x2618,1920,1536);SetupBgWithResource(target_021a0ad0,2176,self+0x2618,0,1920);SetupBgWithResource(target_021a0b20,0,self+0x2618,384,1536);SetupBgWithResource(target_021a0b20,3712,self+0x2618,0,384);}else{ResetScenePosition(self);}}
