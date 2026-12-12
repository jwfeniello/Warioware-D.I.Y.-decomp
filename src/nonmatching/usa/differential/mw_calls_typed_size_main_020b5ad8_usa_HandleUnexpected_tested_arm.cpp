/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleUnexpected main_020b5ad8_usa_HandleUnexpected
#define ExecuteUnwindActions target_020b4fa4
#define RestoreExceptionContextAndJump target_020b67b8
#define DecodeSignedNumber target_020b497c
#define GetExceptionActionType target_020b4c00
#define NextAction target_020b4c1c
/* NAMES END */
typedef unsigned char u8;struct Frame {void *object,*type,*cleanup,*p12,*p16,*spec;};
 struct State {void *type,*object,*cleanup;Frame *latest;void *p16,*p20;u8 *base;int registers[21];};
 struct Info {u8 *start,*record,*action;void *p12,*p16,*p20;};struct Iter {Info info;State state;};
 struct Spec {unsigned count;int jump,offset;};extern "C" u8 *DecodeSignedNumber(u8*,int*);
 extern "C" int GetExceptionActionType(Iter*),NextAction(Iter*);extern "C" void ExecuteUnwindActions(State*,Info*,u8*),RestoreExceptionContextAndJump(State*,Info*,u8*);
extern "C" void HandleUnexpected(State *state,Info *info,Spec *spec,u8 *action){
 u8 *saved=action;ExecuteUnwindActions(state,info,saved);
 Frame *f=(Frame *)(state->base+spec->offset);
 f->object=state->object;f->type=state->type;f->cleanup=state->cleanup;f->spec=saved;
 RestoreExceptionContextAndJump(state,info,info->start+spec->jump);
}
