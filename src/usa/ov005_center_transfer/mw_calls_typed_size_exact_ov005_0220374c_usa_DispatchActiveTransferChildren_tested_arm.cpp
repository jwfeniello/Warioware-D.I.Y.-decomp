/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCenterContainer ov005_0220374c_usa_DispatchActiveTransferChildren
#define DereferenceChildReverseIterator target_0200fff4
#define UpdateWidgetAbsolutePosition target_0200dffc
/* NAMES END */
#include "generated/widget_children.h"
/* A reverse iterator over the container's children, as the C++ library has it;
 * the copies it makes show in the code. */
struct Cur{Item** position;};
struct RCur{Item** current;Cur base;};
#define CHILD_COUNT 204                /* in the container (CDisplayObjectContainer) */
#pragma always_inline on
/* The container's end(), rbegin() and rend(), and the comparison and the
 * step of the iterator. */
static inline void VEnd(Cur* out, Collection* c){out->position=c->list+*(int*)((char*)c+CHILD_COUNT);}
static inline void RBegin(RCur* self, Collection* c){Cur end;VEnd(&end,c);Cur copy=end;self->base.position=copy.position;}
static inline void REnd(RCur* self, Collection* c){Cur end;end.position=c->list;Cur copy=end;self->base.position=copy.position;}
static inline int RNe(RCur* a, RCur* b){return a->base.position!=b->base.position?1:0;}
static inline void RInc(RCur* it){--it->base.position;}

/* Slot 7 of CCenter::MyDisplayObjectContainer, the class of the Center's
 * lists: places the list and calls the same slot of each child that is shown
 * and active, from the last to the first. Probably the drawing. */
extern "C" void UpdateCenterContainer(Collection* owner){
    if(!owner->flags.visible||!owner->state.active)return;
    UpdateWidgetAbsolutePosition(owner);
    RCur it, end;
    RBegin(&it, owner);
    while(REnd(&end, owner), RNe(&it,&end)){
        Collection* child=(Collection*)*DereferenceChildReverseIterator((Iterator*)&it);
        if(child->flags.visible&&child->state.active){
            Item* item=*DereferenceChildReverseIterator((Iterator*)&it);
            item->methods[7](item);
        }
        RInc(&it);
    }
}
