/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructPanel main_02043d54_usa_ConstructPanel
#define ConstructWidgetList_02011758 target_02011758
#define ConstructImageBuffer target_01ff81c4
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructArrayElements target_020b5f70
#define InitTextStringBuffer target_0200c034
#define ConstructMenuControlBase target_0200fe84
/* NAMES END */

typedef unsigned char u8;extern "C"{extern u8 DestructWidget_02012898[];extern u8 target_020c2164[];void ConstructImageBuffer(u8*);void InitTextStringBuffer(u8*);void ConstructMenuControlBase(u8*);void ConstructMenuControlBaseB(u8*);void ConstructWidgetList_02011758(u8*);void ConstructArrayElements(u8*,int,int,void*,void*);}struct Flags{unsigned char flag0:1,flag1:1,flag2:1,flag3:1,flag4:1,flag5:1;};extern "C" u8 *ConstructPanel(u8 *editor){
ConstructMenuControlBase(editor);
*(u8**)(editor)=target_020c2164;
ConstructImageBuffer(editor+0xd8);
ConstructImageBuffer(editor+0x100);
ConstructImageBuffer(editor+0x128);
ConstructImageBuffer(editor+0x150);
ConstructMenuControlBaseB(editor+0x1a8);
ConstructWidgetList_02011758(editor+0x280);
ConstructWidgetList_02011758(editor+0x3f0);
ConstructMenuControlBaseB(editor+0x560);
ConstructWidgetList_02011758(editor+0x638);
ConstructWidgetList_02011758(editor+0x7a8);
ConstructWidgetList_02011758(editor+0x918);
ConstructMenuControlBaseB(editor+0xa88);
ConstructArrayElements(editor+0xb60,2,368,(void*)ConstructWidgetList_02011758,(void*)DestructWidget_02012898);
ConstructMenuControlBaseB(editor+0xe40);
ConstructArrayElements(editor+0xf18,3,368,(void*)ConstructWidgetList_02011758,(void*)DestructWidget_02012898);
InitTextStringBuffer(editor+0x1390);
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
