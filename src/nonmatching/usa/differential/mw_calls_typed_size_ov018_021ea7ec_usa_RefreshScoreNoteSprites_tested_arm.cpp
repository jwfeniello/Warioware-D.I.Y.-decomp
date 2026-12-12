/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshScoreNoteSprites ov018_021ea7ec_usa_RefreshScoreNoteSprites
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define RefreshDrumColumnNotes target_021ea6a8
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8*target_021a2c50;extern int target_021a2bac,target_021a2c48;extern u8 target_021a2760[];void ConfigureScoreTouchRegion(u8*),SetMusicSettingSpriteFrame107(u8*,int),SetMusicSettingSpriteFrame10C(u8*,int),SetPromptTextImmediate(u8*,int),SetSoundEditorPanelFlags_021e6f48(u8*,int),CopyTrackSettingsFromEditor(u8*),PlaySoundEditorOpenCloseSound(u8*);int GetMessageString(u8*,int);}
struct Bar{u8 data[0x114];};
struct W{u8 bytes[368];};extern "C"{void SetSpriteAnimationIndex(u8*,short),SetControlVisibility(u8*,int);}
extern "C" void RefreshDrumColumnNotes(u8*,int);struct Score{signed char data[276];};




extern "C" void RefreshScoreNoteSprites(u8*s){int scroll;(*(short*)(s+0xafc8))=120-(*(int*)(s+0x2b74c))*12;(*(short*)(s+0xafca))=84;(*(short*)(s+0x174f8))=(*(short*)(s+0xafc8));(*(short*)(s+0x174fa))=84;scroll=(*(short*)(s+0xafc8))-120;signed char*notes=((Score*)(target_021a2c50+7))[target_021a2bac].data+target_021a2c48*32;if(target_021a2c48!=4){for(int i=0;i<32;++i){u8*w=((W*)(s+0xb08c))[i].bytes;signed char note=notes[i];SetSpriteAnimationIndex(w+200,target_021a2c48*2+49);*(short*)(s+i*368+0xb0a2)=(-note)*6+72;SetControlVisibility(w,note!=-1);w[32]|=16;int fieldBase=i*368;if(scroll+*(short*)(s+fieldBase+0xb0a0)<-96)SetControlVisibility(w,0);if(scroll+*(short*)(s+fieldBase+0xb0a0)>96)SetControlVisibility(w,0);}for(scroll=32;scroll<128;++scroll){u8*w=((W*)(s+0xb08c))[scroll].bytes;SetControlVisibility(w,0);w[32]&=~16;}}else for(int i=0;i<32;++i)RefreshDrumColumnNotes(s,i);for(int i=0;i<8;++i){int inside=0;if(((int)(*(int*)(s+0x2b74c)))<=i*4&&i*4<((int)(*(int*)(s+0x2b74c)))+16)inside=1;SetControlVisibility(((W*)(s+0x16964))[i].bytes,inside);}SetControlVisibility(s+0x1cf5c,target_021a2c48!=4);SetControlVisibility(s+0x1ba64,target_021a2c48==4);}