typedef unsigned char u8;struct Frame {void *object,*type,*cleanup,*p12,*p16,*spec;};
 struct State {void *type,*object,*cleanup;Frame *latest;void *p16,*p20;u8 *base;int registers[21];};
 struct Info {u8 *start,*record,*action;void *p12,*p16,*p20;};struct Iter {Info info;State state;};
 struct Spec {unsigned count;int jump,offset;};extern "C" u8 *target_020b497c(u8*,int*);
 extern "C" int target_020b4c00(Iter*),target_020b4c1c(Iter*);extern "C" void target_020b4fa4(State*,Info*,u8*),target_020b67b8(State*,Info*,u8*);
extern "C" Frame *main_020b5854_usa_FindMostRecentException(State *state,Info *info){
 Iter it;it.info=*info;it.state=*state;
 int op=target_020b4c00(&it);
 while(true){switch(op){case 13:break;case 1:case 14:default:return 0;case 0:case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:case 12:case 15:case 16:case 17:case 18:op=target_020b4c1c(&it);continue;}break;}
 int offset;target_020b497c(it.info.action+1,&offset);
 Frame *f=(Frame *)(it.state.base+offset);
 state->type=f->type;state->object=f->object;state->cleanup=0;state->latest=f;return f;
}
