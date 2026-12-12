/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayMenuRecordStats ov002_021eab08_usa_DisplayMenuRecordStats_v0
#define ClampInt_021eaaec target_021eaaec
#define SetSpritePosition_021e194c target_021e194c
#define DisplayMenuNumber target_021eb0c8
#define PositionNumberDisplayByDigits target_021eae08
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define SetEntryAnimation target_02011960
#define GetSaveTableEntryD88 target_0202a540
#define GetSaveTableEntryC1E target_0202a510
#define GetSaveTableEntryE3E target_0202a558
#define GetSaveTableEntryCD4 target_0202a528
#define GetMenuStatPrimary target_0202a610
#define GetMenuStatSecondary target_0202a64c
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8 gSaveManager[];struct Cad{u8 pad[0xb10];int mode;};extern Cad gSaveManagerHigh;extern const short target_021ed268[];int GetMenuStatPrimary(u8*,int,int,int),GetMenuStatSecondary(u8*,int,int,int);void ClampInt_021eaaec(int*,int,int),SetSpritePosition_021e194c(u8*,short,short),DisplayMenuNumber(u8*,u8*,int,int),SetEntryAnimation(u8*,int,int);}
extern "C"{extern int target_021a2c04;int GetSaveTableEntryD88(u8*,int,int),GetSaveTableEntryC1E(u8*,int,int),GetSaveTableEntryE3E(u8*,int,int),GetSaveTableEntryCD4(u8*,int,int);void PositionNumberDisplayByDigits(u8*,u8*,int);}

extern "C" void DisplayMenuRecordStats(u8* scene,u8* save){int a,b,c,d;if(!save)save=gSaveManager;a=0;c=0;b=-1;d=-1;int mode=gSaveManagerHigh.mode;int idx=*(int*)(scene+0x2dc48);switch(mode){case 0:a=GetSaveTableEntryD88(save,target_021a2c04,idx);{int value=(scene+idx)[190644];b=(value==255?-1:value);}c=GetSaveTableEntryC1E(save,target_021a2c04,idx);{int value=(scene+idx)[190734];d=(value==255?-1:value);}break;case 1:a=GetSaveTableEntryE3E(save,target_021a2c04,idx);{int value=(scene+idx)[190824];b=(value==255?-1:value);}c=GetSaveTableEntryCD4(save,target_021a2c04,idx);{int value=(scene+idx)[190914];d=(value==255?-1:value);}break;}for(int i=0;i<3;i++)SetSpritePosition_021e194c(scene+0x11154+(i+1)*368,40-(3-(i+1))*8,48);for(int i=0;i<4;i++)SetSpritePosition_021e194c(scene+0x11154+(i+7)*368,40-(4-(i+1))*8,82);for(int i=0;i<3;i++){short x=40-(2-(i+1))*8;SetSpritePosition_021e194c(scene+0x11154+(i+4)*368,x,59);SetSpritePosition_021e194c(scene+0x11154+(i+11)*368,x,93);}ClampInt_021eaaec(&a,0,999);ClampInt_021eaaec(&b,-1,999);ClampInt_021eaaec(&c,0,9999);ClampInt_021eaaec(&d,-1,999);DisplayMenuNumber(scene,scene+70340,3,a);DisplayMenuNumber(scene,scene+71444,3,b);DisplayMenuNumber(scene,scene+72548,4,c);DisplayMenuNumber(scene,scene+74020,3,d);PositionNumberDisplayByDigits(scene,scene+0x12574,b);PositionNumberDisplayByDigits(scene,scene+0x126e4,d);SetEntryAnimation(scene+0x11154,0,1);}
