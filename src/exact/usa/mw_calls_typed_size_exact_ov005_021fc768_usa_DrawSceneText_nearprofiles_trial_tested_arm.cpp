/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferPanelText ov005_021fc768_usa_DrawSceneText_v0
#define NNSi_G2dGetTextDirection target_02037360
#define HandleTextColorModeTag target_0200b8a0
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define QueueCanvasToVram target_01ff87cc
#define DrawTextWithRect target_021f7e90
#define gFont target_021a0a38
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define GetUtf8SequenceLength target_020011ec
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define gMessageBank target_021a2760
#define gBgLayers target_021a0ad0
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define GetMessageString target_0200c3cc
#define FindTransferTextLine target_021de820
/* NAMES END */
typedef unsigned char u8;
struct Direction {signed char x,y;};
struct CharCanvas;
struct CanvasMethods {void (*drawGlyph)();void (*clear)(CharCanvas *,int);void (*clearArea)();};
struct CharCanvas {u8 *base;int width,height;u8 bits;u8 pad[3];unsigned layout;const CanvasMethods *methods;};
struct TextCanvas {CharCanvas *characters;void *font;int horizontalSpacing,verticalSpacing;};
extern "C" {
extern u8 gFont[];int GetSpriteTileNumber(u8*);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas*,u8*,int,int,int);
void NNS_G2dTextCanvasInit(TextCanvas*,CharCanvas*,void*,int,int);
Direction NNSi_G2dGetTextDirection(void*);
void NNSi_G2dTextCanvasDrawText(TextCanvas*,int,int,int,int,const char*,Direction);
int GetUtf8SequenceLength(const char*);
int NNSi_G2dFontGetTextWidth(void*,int,const char*);
}

struct TextExtent {int width,height;};
extern "C"{extern u8 HandleTextColorModeTag[],gMessageBank[],gBgLayers[],*target_021a2b90;
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas*,int,int,int,const char*,u8*,void*,Direction);
void NNSi_G2dTextCanvasDrawString(TextCanvas*,int,int,int,const char*,int,Direction);
void QueueCanvasToVram(u8*,int,int);
const char *GetMessageString(u8*,int),*FindTransferTextLine(u8*,int,int);
void DrawTextWithRect(TextExtent*,TextCanvas*,const char*);}

extern "C" void DrawTransferPanelText(u8 *scene,const char *text){

(*(CanvasMethods**)(scene+0x28c14))->clear((CharCanvas*)(scene+0x28c00),0);

if(text){TextExtent size;DrawTextWithRect(&size,(TextCanvas*)(scene+0x28c18),text);int x,y;y=84-size.height/2;x=(256-size.width)/2;
NNSi_G2dTextCanvasDrawTaggedText((TextCanvas*)(scene+0x28c18),x,y,1,text,HandleTextColorModeTag,0,NNSi_G2dGetTextDirection(*(void**)(scene+0x28c1c)));}
QueueCanvasToVram(scene+0x28bd8,22,32);}
