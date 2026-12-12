/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeUnsignedNumber main_020b4a08_usa_DecodeUnsignedNumber
/* NAMES END */
typedef unsigned char u8;typedef unsigned int u32;
typedef unsigned Value;typedef unsigned char First;
extern "C" u8 *DecodeUnsignedNumber(u8 *p,Value *out){
 Value first=*(First *)p;
 if(!(first&1)){*out=first>>1;return p+1;}
 unsigned b=p[1];
 if(!(first&2)){*out=((unsigned)(first>>2)<<8)|b;return p+2;}
 unsigned c=p[2];
 if(!(first&4)){*out=((unsigned)(first>>3)<<16)|(b<<8)|c;return p+3;}
 unsigned d=p[3];
 *out=((unsigned)(first>>3)<<24)|(b<<16)|(c<<8)|d;return p+4;
}
