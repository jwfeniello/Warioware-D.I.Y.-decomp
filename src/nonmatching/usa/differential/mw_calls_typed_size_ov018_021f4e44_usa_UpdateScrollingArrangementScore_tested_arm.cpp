/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollingArrangementScore ov018_021f4e44_usa_UpdateScrollingArrangementScore
#define gMusicSong target_021a2c1c
#define IsArrangementMode1 target_021f7940
#define SetControlVisibility target_0200ea20
#define IsArrangementMode5 target_021f7928
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateTrackPlayMarker target_021f706c
/* NAMES END */
typedef unsigned char u8;struct W{u8 before[200],image[168];};struct Marks{short lane[5];};extern "C"{extern const Marks target_021fefb0;extern const short target_021fef9c[];extern const int target_021fefbc[];extern u8 *gMusicSong,target_020c94f4[];int IsArrangementMode1(u8*),IsArrangementMode5(u8*);void SetSpriteAnimationIndex(void*,short),SetControlVisibility(void*,int),UpdateTrackPlayMarker(u8*,int,short,int);}
#define I(o) (*(int*)(s+(o)))
#define S(o) (*(short*)(s+(o)))
#define scroll (*(int*)(target_020c94f4+0x1f4))
#define count(s) (IsArrangementMode1(s)?gMusicSong[2]:gMusicSong[6])

extern "C" void UpdateScrollingArrangementScore(u8*s){int t=I(0x1c600);int bar=t/0xf0000;if(bar>=count(s)){bar=0;t=0;}int next=bar+1;if(next>=count(s))next=0;int prev=bar-1;if(IsArrangementMode1(s)||IsArrangementMode5(s)){if(prev<0)prev=gMusicSong[2]-1;if(prev<=0)prev=0;}else if(prev<0)prev=gMusicSong[6]-1;
int x=(t-bar*0xf0000)*192/0xf0000;if(S(0xda28)<128){int pos=x-scroll;if(pos>128)pos=128;S(0xda28)=pos;S(0xdb98)=pos;S(0xdd08)=pos-1;}else scroll=x-128;
I(0x20a4c)=bar;I(0x20a50)=prev;I(0x20a54)=0;I(0x20a58)=next;I(0x20a5c)=0;I(0x20a60)=-scroll;
int left=15-scroll;int first;if(left<=24)first=bar*8;else{first=prev*8;left-=192;}while(left<24){first++;left+=24;}
Marks marks=target_021fefb0;for(int col=0;col<11;++col){short cx=col*24+left;for(int lane=0;lane<5;++lane){int slot=lane*11+col,step=col+first;int bars=count(s);if(!bars)bars=1;if(step>=(bar+1)*8&&step>=bars*8){first=-col;step=col+first;}int notes=(s+lane*192+step)[0x1c620];W*w=&((W*)(s+0x13204))[slot];if(notes){SetSpriteAnimationIndex(w->image,notes+target_021fef9c[lane]);SetControlVisibility(w,1);}else SetControlVisibility(w,0);*(short*)(s+slot*368+0x13218)=cx;*(short*)(s+slot*368+0x1321a)=lane*20+70;((u8*)w)[222]=1;for(int bit=0;bit<4;++bit){if(notes&(1<<bit)){if(bit+step*4==I(0x1c5f0)&&marks.lane[lane]==-1)marks.lane[lane]=target_021fefbc[bit]+cx;}else if(s[0x1c5d0]&&bit+step*4==I(0x1c5f0)&&I(0x1c5cc)==1)s[0x1c5d3]=1;}}}int active=0;for(int i=0;i<5;++i)if((s+(i+11)*368)[0xceb4]&8)active=1;for(int i=0;i<5;++i)UpdateTrackPlayMarker(s,i,marks.lane[i],active);}