/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectAnimationSlots ov019_021fb330_usa_RefreshEditorObjectAnimationSlots
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define GetObjectAnimationByte16 target_02031458
#define SetObjectAnimationPreviewParams target_02032f98
#define GetObjectAnimationByte target_02030fec
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef unsigned char u8;struct Widget{u8 bytes[368];};struct Preview{u8 bytes[280];};extern "C"{extern u8*target_021cb850;struct EditorGlobals{u8 prefix[0xb2c];u8* owner;}; extern EditorGlobals target_021cad24;int GetObjectAnimationByte16(u8*,int,int);u8 GetObjectAnimationByte(u8*,int);void SetObjectAnimationPreviewParams(void*,u8*,int,int,int),SetControlVisibility(void*,int),SetEntryAnimation(void*,int,int),MoveControlToControl(void*,void*);}


extern "C" void RefreshEditorObjectAnimationSlots(u8*s){int color;int k;int frames;int j;if(*(int*)(s+0x2b818)==-1){for(int i=0;i<4;++i){if(GetObjectAnimationByte16(target_021cad24.owner,*(int*)(s+0x2b768),i)){*(int*)(s+0x2b818)=i;break;}}}u8**owner=&target_021cad24.owner;SetObjectAnimationPreviewParams(s+0xeae8,(*owner),*(int*)(s+0x2b768),*(int*)(s+0x2b818),0);*(int*)(s+0xebd8)=2;color=GetObjectAnimationByte((*owner),*(int*)(s+0x2b768));for(k=0;k<4;++k){frames=GetObjectAnimationByte16((*owner),*(int*)(s+0x2b768),k);if(frames){SetControlVisibility((&((Preview*)(s+0x18148))[(k)]),1);SetObjectAnimationPreviewParams((&((Preview*)(s+0x18148))[(k)]),(*owner),*(int*)(s+0x2b768),k,0);SetEntryAnimation((&((Widget*)(s+0x185a8))[(k+20)]),0,color);SetControlVisibility((&((Widget*)(s+0x185a8))[(k+24)]),0);}else{SetEntryAnimation((&((Widget*)(s+0x185a8))[(k+24)]),0,color);SetControlVisibility((&((Widget*)(s+0x185a8))[(k+24)]),1);SetControlVisibility((&((Preview*)(s+0x18148))[(k)]),0);}for(j=0;j<4;++j)SetEntryAnimation((&((Widget*)(s+0x185a8))[(j+k*4)]),0,j<frames?0:4);SetEntryAnimation((&((Widget*)(s+0x185a8))[(k+20)]),0,color);}MoveControlToControl(s+0x1b3a8,(&((Widget*)(s+0x185a8))[(*(int*)(s+0x2b818)+20)]));}