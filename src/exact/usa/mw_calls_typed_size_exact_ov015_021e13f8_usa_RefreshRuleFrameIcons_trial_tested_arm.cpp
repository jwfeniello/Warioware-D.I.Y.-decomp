typedef unsigned char u8;struct Widget{u8 pad[200],image[156];unsigned short low:10,priority:2,high:4;u8 tail[10];};struct Frame{int object,animation,frame;short x,y,w,h,px,py;};extern "C"{extern u8 target_021cad24[];extern int target_020c0b68;Frame* target_021e1a2c(u8*,int);int target_021e19c0(u8*,int),target_02030b08(u8*,int);void target_0200ea20(Widget*,int),target_0200aa2c(u8*,short),target_021dedc4(Widget*,short,short),target_021e15c8(u8*,u8*,Frame*),target_0202fd88(u8*,u8*,int,int,int),target_020307e8(u8*,int),target_021e13f8(u8*),target_021e1088(u8*),target_021e1954(u8*),target_021e1860(u8*,int),target_02005ba4(u8*,int);}

extern "C" void ov015_021e13f8_usa_RefreshRuleFrameIcons_v0(u8*s){
#define icons ((Widget*)(s+0x13efc))
for(int i=0;i<5;i++){
if(!target_021e1a2c(s,i)){target_0200ea20(&icons[i+1],0);target_0200ea20(&icons[i+6],0);target_0200ea20(&icons[i+11],0);}
else{
Widget*a=&icons[i+1];Widget*b;Widget*c;target_0200ea20(a,1);
target_0200ea20(&icons[i+6],1);
target_0200aa2c(a->image,target_021e19c0(s,i)+57);
bool visible=!target_02030b08(*(u8**)(target_021cad24+0xb2c),i);
if(visible)target_0200ea20(&icons[i+11],1);else target_0200ea20(&icons[i+11],0);
c=&icons[i+11];
int style;switch(target_021e19c0(s,i)){case 2:style=1;break;default:case 0:case 1:case 3:case 4:case 5:case 6:case 7:case 8:style=0;break;}
target_0200aa2c(c->image,style+66);
Frame*f=target_021e1a2c(s,i);
b=&icons[i+6];target_021dedc4(a,f->px,f->py);target_021dedc4(b,f->px,f->py);target_021dedc4(c,f->px,f->py);
b->priority=1;target_021e15c8(s,b->image,f);}}}
