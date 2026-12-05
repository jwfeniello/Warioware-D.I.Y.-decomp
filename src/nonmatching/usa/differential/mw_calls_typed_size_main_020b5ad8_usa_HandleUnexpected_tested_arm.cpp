typedef unsigned char u8;struct Frame {void *object,*type,*cleanup,*p12,*p16,*spec;};
 struct State {void *type,*object,*cleanup;Frame *latest;void *p16,*p20;u8 *base;int registers[21];};
 struct Info {u8 *start,*record,*action;void *p12,*p16,*p20;};struct Iter {Info info;State state;};
 struct Spec {unsigned count;int jump,offset;};extern "C" u8 *target_020b497c(u8*,int*);
 extern "C" int target_020b4c00(Iter*),target_020b4c1c(Iter*);extern "C" void target_020b4fa4(State*,Info*,u8*),target_020b67b8(State*,Info*,u8*);
extern "C" void main_020b5ad8_usa_HandleUnexpected(State *state,Info *info,Spec *spec,u8 *action){
 u8 *saved=action;target_020b4fa4(state,info,saved);
 Frame *f=(Frame *)(state->base+spec->offset);
 f->object=state->object;f->type=state->type;f->cleanup=state->cleanup;f->spec=saved;
 target_020b67b8(state,info,info->start+spec->jump);
}
