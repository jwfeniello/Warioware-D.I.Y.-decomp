/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScoreGridTiles ov018_021ea40c_usa_DrawScoreGridTiles
#define GetTilemapCell target_0200967c
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define GetTilemapCellAddress target_020099ec
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8*gMusicEditSong;extern int gMusicEditPatternIndex,gMusicEditTrack;extern u8 gMessageBank[];void ConfigureScoreTouchRegion(u8*),SetMusicSettingSpriteFrame107(u8*,int),SetMusicSettingSpriteFrame10C(u8*,int),SetPromptTextImmediate(u8*,int),SetSoundEditorPanelFlags_021e6f48(u8*,int),CopyTrackSettingsFromEditor(u8*),PlaySoundEditorOpenCloseSound(u8*);int GetMessageString(u8*,int);}
typedef unsigned short u16;struct Score{signed char notes[276];};extern "C"{extern u8 target_021a0ad0[];u16*GetTilemapCellAddress(u8*,int,int);u16 GetTilemapCell(u8*,int,int);}

extern "C" void DrawScoreGridTiles(u8*s){int marks[16];int prev=0;{int i=0;if(i<16){do{marks[i]=2;++i;}while(i<16);}}signed char*p=((Score*)(gMusicEditSong+7))[gMusicEditPatternIndex].notes;if(*(short*)(s+0x26c2)==0){int page=*(int*)(s+0x2b74c);if(gMusicEditTrack!=4){for(int i=0;i<16;++i){if(*(int*)(s+0x2b754)==page+i)marks[i]=1;else if(p[gMusicEditTrack*32+page+i]==-1)marks[i]=2;else marks[i]=0;}}else for(int i=0;i<16;++i){if(*(int*)(s+0x2b754)==page+i)marks[i]=1;else if(p[page+i+224]!=-1&&p[page+i+128]!=-1)marks[i]=0;else marks[i]=2;}}u16*col=GetTilemapCellAddress(target_021a0ad0,3,1);u16 stride=*(u16*)(target_021a0ad0+10);for(int i=0;i<8;++i){int step=*(int*)(s+0x2b74c)+2*i;int sel=*(int*)(s+0x2b754);int first=prev+(step==sel?1:marks[2*i])*3;prev=(step+1==sel)?1:marks[2*i+1];int mid=(step==sel?1:marks[2*i])*3+prev;u16 a=GetTilemapCell(s+0x2588,0,first),b=GetTilemapCell(s+0x2588,1,mid),c=GetTilemapCell(s+0x2588,2,prev);u16*dst=col;for(int j=0;j<19;++j){dst[0]=a;dst[1]=b;dst[2]=c;dst+=stride;}col+=3;}}