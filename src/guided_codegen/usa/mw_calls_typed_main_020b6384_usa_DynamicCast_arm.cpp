typedef unsigned char u8;struct Frame {void *object,*type,*cleanup,*p12,*p16,*spec;};
 struct State {void *type,*object,*cleanup;Frame *latest;void *p16,*p20;u8 *base;int registers[21];};
 struct Info {u8 *start,*record,*action;void *p12,*p16,*p20;};struct Iter {Info info;State state;};
 struct Spec {unsigned count;int jump,offset;};extern "C" u8 *target_020b497c(u8*,int*);
 extern "C" int target_020b4c00(Iter*),target_020b4c1c(Iter*);extern "C" void target_020b4fa4(State*,Info*,u8*),target_020b67b8(State*,Info*,u8*);
extern "C" void target_020b4af8(void*,Info*),target_020b646c(),target_020b66c8(State*,Info*),target_020b5d14(State*,int,int),target_020b5ad8(State*,Info*,void*,u8*);extern "C" Frame *target_020b5854(State*,Info*);extern "C" u8 *target_020b5b38(State*,Info*,int*),*target_020b4a08(u8*,unsigned*);extern "C" int target_020b64bc(void*,void*,int*),target_020b59a8(void*,void*);
struct Search {void *object,*from,*to,*cross;bool crossPublic,crossAmbig,basePublic;void *down;bool downPublic,downAmbig;void *last;bool found,active;};extern "C" void target_020b6154(void*,void*,Search*);
extern "C" void *main_020b6384_usa_DynamicCast(u8 *object,void *from,void *to,int){
 int *prefix=*(int **)object-2;
 if(!prefix[1])return 0;
 Search q;
 q.object=object;q.from=from;q.to=to;q.cross=0;q.crossPublic=false;q.crossAmbig=false;q.basePublic=false;
 q.down=0;q.downPublic=false;q.downAmbig=false;q.last=0;q.found=false;q.active=true;
 target_020b6154(object+prefix[0],(void*)prefix[1],&q);
 if(q.down && q.downPublic && !q.downAmbig)return q.down;
 if(q.cross && q.crossPublic && q.basePublic && !q.crossAmbig)return q.cross;
 return 0;
}
