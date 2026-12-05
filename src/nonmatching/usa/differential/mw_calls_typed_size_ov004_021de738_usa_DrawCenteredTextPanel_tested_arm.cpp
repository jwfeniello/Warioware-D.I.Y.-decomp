#include "src/guided_codegen/usa/overlay4_label_canvas.h"
extern "C" {int target_0200b738(void*,int,const char*),target_0200b788(void*,int,const char*);void target_01ff87fc(u8*,int,int,int,int);}

struct PanelOptions {int palette;int fill;int charSpacing;int lineSpacing;int slot;u8 tagged;};


extern "C" void ov004_021de738_usa_DrawCenteredTextPanel(u8* scene,int bank,int tile,const char* text,int left,int top,int width,int volatile height,PanelOptions volatile options){
CharCanvas chars;TextCanvas canvas;
target_02009770(target_021a0ad0+20*target_02009c9c(bank),left,top,tile|(options.palette<<12),width,height);
target_0208b098(&chars,*(u8**)(scene+4+options.slot*40),width,height,4);target_0203734c(&canvas,&chars,target_021a0a38,options.charSpacing,options.lineSpacing);chars.methods->clear(&chars,options.fill);
int x,y;if(options.tagged){x=(width*8-target_0200b738(canvas.font,canvas.horizontalSpacing,text))/2;
int lines=target_0200b788(canvas.font,canvas.horizontalSpacing,text);y=(height*8-(lines*12+(lines-1)*options.lineSpacing))/2;}
else{x=(width*8-target_0208a1cc(canvas.font,canvas.horizontalSpacing,text))/2;y=(height*8-target_0208a158(canvas.font,canvas.verticalSpacing,text))/2+1;}
target_0200bf04(&canvas,x,y,1,text,target_0200b8a0,0);target_01ff87fc(scene+options.slot*40,bank,0,tile*32,width*height*32);}