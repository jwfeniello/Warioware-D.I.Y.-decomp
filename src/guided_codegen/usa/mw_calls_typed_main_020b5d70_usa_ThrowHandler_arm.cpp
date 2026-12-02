typedef unsigned char u8;struct Frame {void *object,*type,*cleanup,*p12,*p16,*spec;};
 struct State {void *type,*object,*cleanup;Frame *latest;void *p16,*p20;u8 *base;int registers[21];};
 struct Info {u8 *start,*record,*action;void *p12,*p16,*p20;};struct Iter {Info info;State state;};
 struct Spec {unsigned count;int jump,offset;};extern "C" u8 *target_020b497c(u8*,int*);
 extern "C" int target_020b4c00(Iter*),target_020b4c1c(Iter*);extern "C" void target_020b4fa4(State*,Info*,u8*),target_020b67b8(State*,Info*,u8*);
extern "C" void target_020b4af8(void*,Info*),target_020b646c(),target_020b66c8(State*,Info*),target_020b5d14(State*,int,int),target_020b5ad8(State*,Info*,void*,u8*);extern "C" Frame *target_020b5854(State*,Info*);extern "C" u8 *target_020b5b38(State*,Info*,int*),*target_020b4a08(u8*,unsigned*);extern "C" int target_020b64bc(void*,void*,int*),target_020b59a8(void*,void*);
extern "C" void main_020b5d70_usa_ThrowHandler(State *state){
 Info info;target_020b4af8(state->p16,&info);
 if(!info.record)target_020b646c();
 target_020b66c8(state,&info);
 if(state->type)state->latest=0;else{state->latest=target_020b5854(state,&info);if(!state->latest)target_020b646c();}
 int adjustment;u8 *p=target_020b5b38(state,&info,&adjustment);
 struct Decoded {unsigned type,jump;int offset;} d;
 d.type=(unsigned)p[1]|((unsigned)p[2]<<8)|((unsigned)p[3]<<16)|((unsigned)p[4]<<24);
 u8 *next=target_020b4a08(p+5,&d.jump);target_020b497c(next,&d.offset);
 target_020b4fa4(state,&info,p);
 target_020b5d14(state,d.offset,adjustment);
 target_020b67b8(state,&info,info.start+d.jump);
}
