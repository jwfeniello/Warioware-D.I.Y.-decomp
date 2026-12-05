typedef unsigned char u8;typedef unsigned long long u64;struct Record{u8 data[240];};extern "C"{extern u8 *target_022557a8,target_0224ee94[];extern u64 target_0224f13c[];void target_0209561c(void*,int,int);void target_020956d8(void*,void*,int);int target_020a8d1c(void*,void*,int);void target_02214714(int,void*);int target_022146d0(void*);void target_0223ced8(int);}
extern "C" int ov030_0224a764_usa_FormatDecimalWidth(char *out,u64 n,int width){int size=0;if(n>=100000000000000000ULL)return -1;int started=0;
 for(int i=0;i<16;i++){u64 place=target_0224f13c[i];if(n>=place){unsigned digit=n/place;out[size]=digit+'0';n-=digit*place;started=1;++size;}
 else if(started||17-i<=width){out[size]='0';++size;}}out[size]=n+'0';return size+1;}
