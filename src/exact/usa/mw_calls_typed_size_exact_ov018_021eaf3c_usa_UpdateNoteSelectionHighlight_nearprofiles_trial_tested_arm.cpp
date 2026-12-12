/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateNoteSelectionHighlight_021eaf3c ov018_021eaf3c_usa_UpdateNoteSelectionHighlight_v0
#define gMusicEditTrack target_021a2c48
#define SetControlVisibility target_0200ea20
#define SetAnimationIfChanged target_0200aa6c
/* NAMES END */
typedef unsigned char u8;
extern "C"{extern int gMusicEditTrack;void SetAnimationIfChanged(u8*,short),SetControlVisibility(u8*,int);}
struct Box{u8 pad[0x1fc];int x1,y1,x2,y2;u8 pad2[0x220-0x20c];u8 on;u8 pad3[0x23c-0x221];int on2;};
extern "C"{extern Box target_020c94f4;}

extern "C" void UpdateNoteSelectionHighlight_021eaf3c(u8*s){
  if((*(int*)(s+0x2bf18))!=-1){
    int page=(*(int*)(s+0x2b74c))*12,dx=(*(int*)(s+0x2bf10));
    int left=(*(int*)(s+0x2bf00))+dx,right=(*(int*)(s+0x2bf08))+dx;
    if(left< -page)left=-page;
    if(right>384-page)right=384-page;
    int end=right/12;
    SetAnimationIfChanged(s+0xac2c,end-left/12+154);
    {int sum=left+right;*(short*)(s+0xab78)=(*(int*)(s+0x2b74c))*12/2+32+sum/4;}
    *(short*)(s+0xab7a)=gMusicEditTrack*24+58;
    SetControlVisibility(s+0xab64,1);
    page=(*(int*)(s+0x2b74c))*12;dx=(*(int*)(s+0x2bf10));
    int a=(*(int*)(s+0x2bf00))+dx,b=(*(int*)(s+0x2bf08))+dx;int x1=(a+page)/2,x2=(b+page)/2;
    if(x1<0)x1=0;
    if(x2>192)x2=192;
    target_020c94f4.x1=x1+32;
    target_020c94f4.y1=gMusicEditTrack*24+53;
    target_020c94f4.x2=x2+32;
    target_020c94f4.y2=gMusicEditTrack*24+63;
    target_020c94f4.on=1;
    target_020c94f4.on2=1;
  }else SetControlVisibility(s+0xab64,0);
}
