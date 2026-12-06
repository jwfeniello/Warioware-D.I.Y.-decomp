#include "src/guided_codegen/usa/widget_children.h"
struct Cur{Item** position;};
struct RCur{Item** current;Cur base;};
#pragma always_inline on
static inline void VEnd(Cur* out, Collection* c){out->position=c->list+*(int*)((char*)c+204);}
static inline void RBegin(RCur* self, Collection* c){Cur end;VEnd(&end,c);Cur copy=end;self->base.position=copy.position;}
static inline void REnd(RCur* self, Collection* c){Cur end;end.position=c->list;Cur copy=end;self->base.position=copy.position;}
static inline int RNe(RCur* a, RCur* b){return a->base.position!=b->base.position?1:0;}
static inline void RInc(RCur* it){--it->base.position;}

extern "C" void ov005_0220374c_usa_DispatchActiveTransferChildren(Collection* owner){
    if(!owner->flags.visible||!owner->state.active)return;
    target_0200dffc(owner);
    RCur it, end;
    RBegin(&it, owner);
    while(REnd(&end, owner), RNe(&it,&end)){
        Collection* child=(Collection*)*target_0200fff4((Iterator*)&it);
        if(child->flags.visible&&child->state.active){
            Item* item=*target_0200fff4((Iterator*)&it);
            item->methods[7](item);
        }
        RInc(&it);
    }
}
