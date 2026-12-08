typedef unsigned char u8;typedef unsigned short u16;
extern "C"{int target_02031458(u8*,int,int),target_0202ed94(u8*,int,int),target_020318e8(u8*,u8*,int,int),target_0202eed8(u8*,int,int);u8 target_02030fec(u8*,int),target_0202e5f0(u8*,int);void target_0202e5d4(u8*,int,u8),target_02031a70(u8*,u8*,u8*,int),target_020955c4(u8*,u8*,unsigned);}


extern "C" int main_0202faa0_usa_CopyMicrogameObjectAnimation(u8*dest,u8*source,int from,int to,int fromAnim,int toAnim){
if(!source)return 0;if(from<0||from>=15)return 0;if(to<0||to>=15)return 0;if(fromAnim<0||fromAnim>=4)return 0;if(toAnim<0||toAnim>=4)return 0;
if(!target_02031458(source,from,fromAnim))return 0;if(!target_0202ed94(dest,to,toAnim))return 0;
int so=from*0x88,d=to*0x88,da=toAnim*0x1c,sa=fromAnim*0x1c;
target_02031a70(dest,source+0xb11f+so+sa,dest+0xb11f+d+da,0);
{int pass=0;if(pass<4){do{if(target_020318e8(dest,source+0xb11f+d+da,to,toAnim))target_02031a70(dest,source+0xb11f+d+da,dest+0xb11f+d+da,1);++pass;}while(pass<4);}}
int sourceSize=target_02030fec(source,from),destSize=target_02030fec(dest,to);
target_0202e5d4(dest+0xb104+d,toAnim,target_0202e5f0(source+0xb104+so,fromAnim));
if(sourceSize!=destSize)return 0;
int side=source[0xb104+so]+1;
target_020955c4(source+0x3104+source[so+sa+0xb11b]*128,dest+0x3104+dest[d+da+0xb11b]*128,(u16)(side*side)*128);
for(int i=1;i<source[so+sa+0xb11a];++i){if(!target_0202eed8(dest,to,toAnim))return 0;
int side=source[so+0xb104]+1;
target_020955c4(source+0x3104+source[so+sa+i+0xb11b]*128,dest+0x3104+dest[d+da+i+0xb11b]*128,(u16)(side*side)*128);}
return 1;}