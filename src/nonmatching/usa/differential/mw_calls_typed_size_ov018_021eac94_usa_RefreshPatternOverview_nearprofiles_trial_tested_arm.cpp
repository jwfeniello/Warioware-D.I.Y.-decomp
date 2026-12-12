/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteAnimationIndex target_0200aa2c
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8*target_021a2c50;extern int target_021a2bac,target_021a2c48;extern u8 target_021a2760[];void ConfigureScoreTouchRegion(u8*),SetMusicSettingSpriteFrame107(u8*,int),SetMusicSettingSpriteFrame10C(u8*,int),SetPromptTextImmediate(u8*,int),SetSoundEditorPanelFlags_021e6f48(u8*,int),CopyTrackSettingsFromEditor(u8*),PlaySoundEditorOpenCloseSound(u8*);int GetMessageString(u8*,int);}
struct Bar{u8 data[0x114];};
struct W{u8 bytes[368];};extern "C"{void SetSpriteAnimationIndex(u8*,short),SetControlVisibility(u8*,int);}
extern "C" const short target_021fb100[];
struct Score{signed char data[276];};

extern "C" void ov018_021eac94_usa_RefreshPatternOverview_v0(u8*s){signed char* p;for(int col=0;col<8;++col){for(int row=0;row<4;++row){int mask=0; p=(((Score*)(target_021a2c50+7))[target_021a2bac].data);for(int bit=3;bit>=0;--bit){mask<<=1;if((p+col*4+row*32)[bit]!=-1)mask|=1;}u8*w=((W*)(s+0x6214))[col+(row*8+4)].bytes;SetSpriteAnimationIndex(w+200,mask+target_021fb100[row]);w[32]&=~16;}int mask=0; p=(((Score*)(target_021a2c50+7))[target_021a2bac].data);for(int bit=3;bit>=0;--bit){mask<<=1;int lane;int step=bit+(col<<2);signed char*cell=step+p;for(lane=0;lane<4;++lane)if((((signed char*)cell)+(lane<<5))[128]!=-1)break;if(lane!=4)mask|=1;}u8*w=((W*)(s+0x6214))[col+36].bytes;SetSpriteAnimationIndex(w+200,mask+126);w[32]&=~16;}}
