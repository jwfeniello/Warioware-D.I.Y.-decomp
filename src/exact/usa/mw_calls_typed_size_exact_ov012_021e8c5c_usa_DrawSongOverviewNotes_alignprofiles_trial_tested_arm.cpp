/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSongOverviewNotes ov012_021e8c5c_usa_DrawSongOverviewNotes_v0
#define SetControlVisibility target_0200ea20
#define GetSpriteTileNumber target_0200aa84
#define CopyCanvasSurface target_01ff8230
#define DrawGlyphWithDefault target_01ff8724
#define IsGameTrackInUse target_020309f4
#define SetEntryAnimation target_02011960
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8 target_021cad24[];int IsGameTrackInUse(u8*,int),GetSpriteTileNumber(u8*);void SetEntryAnimation(u8*,int,int),SetControlVisibility(u8*,int),CopyCanvasSurface(u8*,u8*),SetCanvasPixel(u8*,int,int,int),DrawGlyphWithDefault(u8*,int,int);}

#define PUT(o,x,y,t) SetCanvasPixel(scene+(o),(x),(y),(t))
#pragma always_inline on
static inline void RowA(u8* scene,signed char* row,int track){for(int step=0;step<16;step++)if(row[step]!=-1){PUT(9952,step*3+16,track*12+8,5);PUT(9952,step*3+17,track*12+8,track+6);PUT(9952,step*3+16,track*12+9,track+6);PUT(9952,step*3+17,track*12+9,track+6);}}
static inline void RowB(u8* scene,signed char* row,int track){for(int step=0;step<16;step++)if(row[step+16]!=-1){PUT(9992,step*3,track*12+8,5);PUT(9992,step*3+1,track*12+8,track+6);PUT(9992,step*3,track*12+9,track+6);PUT(9992,step*3+1,track*12+9,track+6);}}
static inline void RowB2(u8* scene,signed char* row,int track){row+=16;for(int step=0;step<16;step++)if(row[step]!=-1){PUT(9992,step*3,track*12+8,5);PUT(9992,step*3+1,track*12+8,track+6);PUT(9992,step*3,track*12+9,track+6);PUT(9992,step*3+1,track*12+9,track+6);}}

extern "C" void DrawSongOverviewNotes(u8* scene){
int available;u8** owner=(u8**)(target_021cad24+0xb2c);
int alternate=(*owner)[0xe605]==1;
available=IsGameTrackInUse(*owner,0);
SetEntryAnimation(scene+0x10bb4,0,!available);
SetControlVisibility(scene+69268,available);SetControlVisibility(scene+69636,available);SetControlVisibility(scene+70004,available);SetControlVisibility(scene+70372,available);SetControlVisibility(scene+70740,available);
if(alternate){*(short*)(scene+71382)=-16;*(short*)(scene+71750)=-16;*(short*)(scene+89414)=-16;SetControlVisibility(scene+0x15d0c,available);SetControlVisibility(scene+0x16ad4,available);}
else{*(short*)(scene+71382)=0;*(short*)(scene+71750)=0;*(short*)(scene+89414)=0;SetControlVisibility(scene+0x15d0c,available);SetControlVisibility(scene+0x16ad4,0);}
if(available){
CopyCanvasSurface(scene+0x26e0,scene+0x2690);CopyCanvasSurface(scene+0x2708,scene+0x26b8);
int step;
signed char (*nt)[32]=(signed char(*)[32])(*owner+0xb961);int track;
for(track=0;track<4;track++){
for(step=0;step<16;step++)if(nt[track][step]!=-1){PUT(9952,step*3+16,track*12+8,5);PUT(9952,step*3+17,track*12+8,track+6);PUT(9952,step*3+16,track*12+9,track+6);PUT(9952,step*3+17,track*12+9,track+6);}
for(int step=0;step<16;step++)if(nt[track][step+16]!=-1){PUT(9992,step*3,track*12+8,5);PUT(9992,step*3+1,track*12+8,track+6);PUT(9992,step*3,track*12+9,track+6);PUT(9992,step*3+1,track*12+9,track+6);}
}
for(step=0;step<32;step++){bool beat=false;for(int drum=0;drum<4;drum++)if(nt[drum+4][step]!=-1){beat=true;break;}
if(beat){if(step<16){PUT(9952,step*3+16,56,5);PUT(9952,step*3+17,56,10);PUT(9952,step*3+16,57,10);PUT(9952,step*3+17,57,10);}
else{PUT(9992,(step-16)*3,56,5);PUT(9992,(step-16)*3+1,56,10);PUT(9992,(step-16)*3,57,10);PUT(9992,(step-16)*3+1,57,10);}}}
DrawGlyphWithDefault(scene+0x26e0,24,GetSpriteTileNumber(scene+0x10c7c)<<7);DrawGlyphWithDefault(scene+0x2708,24,(GetSpriteTileNumber(scene+0x10c7c)<<7)+2048);}}
