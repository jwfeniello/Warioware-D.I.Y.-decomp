#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" Callback target_020bfc00[];
extern "C" Callback target_020c1478[];
extern "C" Callback target_020c167c[];
extern "C" Callback target_020c16bc[];
extern "C" Callback target_020c16fc[];
extern "C" Callback target_020c173c[];
extern "C" Callback target_020c177c[];
extern "C" Callback target_020c17bc[];
extern "C" Callback target_020c17fc[];
static inline Callback adjustCallback(Callback cb,int adjustment){cb.encodedThisAdjustment+=adjustment;return cb;}
extern "C" void main_020b71c4_usa_InitEventCallbacks(){
target_020c173c[3]=target_020c1478[16];
target_020c173c[4]=target_020bfc00[0];
target_020c177c[4]=target_020bfc00[0];
target_020c17bc[4]=target_020bfc00[0];
target_020c17fc[4]=target_020bfc00[0];
target_020c167c[4]=target_020bfc00[0];
target_020c16bc[4]=target_020bfc00[0];
target_020c16fc[4]=target_020bfc00[0];
target_020c173c[5]=target_020c1478[28];
target_020c173c[6]=target_020c1478[6];
target_020c173c[7]=adjustCallback(target_020c1478[33],-112);
target_020c177c[3]=target_020c1478[30];
target_020c177c[5]=target_020c1478[5];
target_020c177c[6]=target_020c1478[17];
target_020c177c[7]=adjustCallback(target_020c1478[15],-112);
target_020c17bc[3]=target_020c1478[10];
target_020c17bc[5]=target_020c1478[11];
target_020c17bc[6]=target_020c1478[14];
target_020c17bc[7]=adjustCallback(target_020c1478[20],-112);
target_020c17fc[3]=target_020c1478[18];
target_020c17fc[5]=target_020c1478[19];
target_020c17fc[6]=target_020c1478[4];
target_020c17fc[7]=adjustCallback(target_020c1478[9],-112);
target_020c167c[3]=target_020c1478[1];
target_020c167c[5]=target_020c1478[8];
target_020c167c[6]=target_020c1478[27];
target_020c167c[7]=adjustCallback(target_020c1478[3],-112);
target_020c16bc[3]=target_020c1478[45];
target_020c16bc[5]=target_020c1478[46];
target_020c16bc[6]=target_020c1478[0];
target_020c16bc[7]=adjustCallback(target_020c1478[52],-112);
target_020c16fc[3]=target_020c1478[50];
target_020c16fc[5]=target_020c1478[49];
target_020c16fc[6]=target_020c1478[48];
target_020c16fc[7]=adjustCallback(target_020c1478[47],-112);
}
