typedef unsigned char u8;
struct Direction {signed char x,y;};
struct CharCanvas;
struct CanvasMethods {void (*drawGlyph)();void (*clear)(CharCanvas *,int);void (*clearArea)();};
struct CharCanvas {u8 *base;int width,height;u8 bits;u8 pad[3];unsigned layout;const CanvasMethods *methods;};
struct TextCanvas {CharCanvas *characters;void *font;int horizontalSpacing,verticalSpacing;};
extern "C" {
extern u8 target_021a0a38[];int target_0200aa84(u8*);
void target_0208b0c4(CharCanvas*,u8*,int,int,int);
void target_0203734c(TextCanvas*,CharCanvas*,void*,int,int);
Direction target_02037360(void*);
void target_0208b7c8(TextCanvas*,int,int,int,int,const char*,Direction);
int target_020011ec(const char*);
int target_0208a1cc(void*,int,const char*);
}

struct TextExtent {int width,height;};
extern "C"{extern u8 target_0200b8a0[],target_021a2760[],target_021a0ad0[],*target_021a2b90;
void target_0208b9cc(TextCanvas*,int,int,int,const char*,u8*,void*,Direction);
void target_0208b5ac(TextCanvas*,int,int,int,const char*,int,Direction);
void target_01ff87cc(u8*,int,int);
const char *target_0200c3cc(u8*,int),*target_021de820(u8*,int,int);
void target_021f7e90(TextExtent*,TextCanvas*,const char*);}

extern "C" void ov005_021fc768_usa_DrawSceneText_v0(u8 *scene,const char *text){

(*(CanvasMethods**)(scene+0x28c14))->clear((CharCanvas*)(scene+0x28c00),0);

if(text){TextExtent size;target_021f7e90(&size,(TextCanvas*)(scene+0x28c18),text);int x,y;y=84-size.height/2;x=(256-size.width)/2;
target_0208b9cc((TextCanvas*)(scene+0x28c18),x,y,1,text,target_0200b8a0,0,target_02037360(*(void**)(scene+0x28c1c)));}
target_01ff87cc(scene+0x28bd8,22,32);}
