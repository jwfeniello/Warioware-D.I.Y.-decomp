
typedef unsigned char u8;extern "C"{extern u8 target_02012898[];extern u8 target_020c2164[];void target_01ff81c4(u8*);void target_0200c034(u8*);void target_0200fe84(u8*);void target_0200feb4(u8*);void target_02011758(u8*);void target_020b5f70(u8*,int,int,void*,void*);}struct Flags{unsigned char flag0:1,flag1:1,flag2:1,flag3:1,flag4:1,flag5:1;};extern "C" u8 *main_02043d54_usa_ConstructPanel(u8 *editor){
target_0200fe84(editor);
*(u8**)(editor)=target_020c2164;
target_01ff81c4(editor+0xd8);
target_01ff81c4(editor+0x100);
target_01ff81c4(editor+0x128);
target_01ff81c4(editor+0x150);
target_0200feb4(editor+0x1a8);
target_02011758(editor+0x280);
target_02011758(editor+0x3f0);
target_0200feb4(editor+0x560);
target_02011758(editor+0x638);
target_02011758(editor+0x7a8);
target_02011758(editor+0x918);
target_0200feb4(editor+0xa88);
target_020b5f70(editor+0xb60,2,368,(void*)target_02011758,(void*)target_02012898);
target_0200feb4(editor+0xe40);
target_020b5f70(editor+0xf18,3,368,(void*)target_02011758,(void*)target_02012898);
target_0200c034(editor+0x1390);
*(int*)(editor+0x1a0)=0;
*(int*)(editor+0x1a4)=0;
*(int*)(editor+0x13e8)=0;
*(int*)(editor+0x13ec)=0;
*(u8*)(editor+0x13f0)=1;
*(u8*)(editor+0x13f1)=0;
*(u8*)(editor+0x13f2)=24;
*(u8*)(editor+0x13f3)=0;
{u8 v=editor[0x1400];v&=~1;v&=~2;editor[0x1400]=v;v&=~4;v&=~8;editor[0x1400]=v;v&=~16;v&=~32;editor[0x1400]=v;}
*(int*)(editor+0x13dc)=-1;
*(int*)(editor+0x13e0)=-1;
*(int*)(editor+0x13e4)=0;
*(short*)(editor+0x13fa)=2;
*(short*)(editor+0x13fc)=2;
*(short*)(editor+0x13fe)=0;
*(u8*)(editor+0x13f4)=8;
*(u8*)(editor+0x13f5)=0;
for(int i=0;i<2;++i)editor[0x13f6+i]=0;
*(u8*)(editor+0x13f8)=0;
*(short*)(editor+0x1368)=24;
return editor;
}
