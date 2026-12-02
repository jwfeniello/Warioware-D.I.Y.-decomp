typedef unsigned char u8;struct Frame {void *object,*type,*cleanup,*p12,*p16,*spec;};
 struct State {void *type,*object,*cleanup;Frame *latest;void *p16,*p20;u8 *base;int registers[21];};
 struct Info {u8 *start,*record,*action;void *p12,*p16,*p20;};struct Iter {Info info;State state;};
 struct Spec {unsigned count;int jump,offset;};extern "C" u8 *target_020b497c(u8*,int*);
 extern "C" int target_020b4c00(Iter*),target_020b4c1c(Iter*);extern "C" void target_020b4fa4(State*,Info*,u8*),target_020b67b8(State*,Info*,u8*);
extern "C" void target_020b4af8(void*,Info*),target_020b646c(),target_020b66c8(State*,Info*),target_020b5d14(State*,int,int),target_020b5ad8(State*,Info*,void*,u8*);extern "C" Frame *target_020b5854(State*,Info*);extern "C" u8 *target_020b5b38(State*,Info*,int*),*target_020b4a08(u8*,unsigned*);extern "C" int target_020b64bc(void*,void*,int*),target_020b59a8(void*,void*);
extern "C" u8 *main_020b5b38_usa_FindExceptionHandler(State *state,Info *info,int *adjustment){
 Iter it;it.info=*info;it.state=*state;
 int op=target_020b4c00(&it);
 for(;;){switch(op){
 case 12:{
 u8 *p=it.info.action;
 struct Catch {void *type;unsigned jump;int offset;} d;
 d.type=(void *)((unsigned)p[1]|((unsigned)p[2]<<8)|((unsigned)p[3]<<16)|((unsigned)p[4]<<24));
 u8 *next=target_020b4a08(p+5,&d.jump);target_020b497c(next,&d.offset);
 if(!target_020b64bc(state->type,d.type,adjustment))break;goto found;}
 case 15:{
 struct Allowed {unsigned count,jump;int offset;u8 *types;} d;
 u8 *p=target_020b4a08(it.info.action+1,&d.count);
 p=target_020b4a08(p,&d.jump);d.types=target_020b497c(p,&d.offset);
 if(!target_020b59a8(state->type,&d))target_020b5ad8(state,info,&d,it.info.action);
 break;}
 case 1:case 14:default:target_020b646c();goto found;
 case 0:case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:case 13:case 16:case 17:case 18:case 19: break;
 }
 op=target_020b4c1c(&it);
 }
found:return it.info.action;
}
