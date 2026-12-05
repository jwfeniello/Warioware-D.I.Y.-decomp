typedef unsigned char u8;struct State {u8 x,y;u8 padding[2];u8 table[256];};
extern "C" void main_020780d0_usa_CRYPT_RC4Init(State *state,const u8 *key,u8 length){
 state->x=0; state->y=0;
 if(length>16)length=16;
 u8 *table=state->table;
 for(int i=0;i<256;i++)table[i]=(u8)i;
 u8 keyIndex=0,j=0;
 for(int i=0;i<256;i++){
 u8 value=table[i];
 j+=(value+key[keyIndex]);
 table[i]=table[j];table[j]=value;
 if(++keyIndex==(u8)length)keyIndex=0;
 }
}
