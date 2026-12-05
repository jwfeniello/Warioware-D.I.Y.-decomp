struct Vector{void** data; unsigned size,capacity;};struct Allocator{char tag;};
extern "C"{Allocator* target_020b68d0(Allocator*,unsigned);void target_02001e14(Vector*,unsigned,Allocator);void* target_020a8c64(void*,const void*,unsigned);}



extern "C" Vector* main_020113c4_usa_CopyWidgetVector(Vector* v,const Vector* volatile other){v->data=0;v->size=0;v->capacity=0;void** end=(other->data)+other->size;int count=((char*)end-(char*)(other->data))/4;if(count){Allocator a,b;target_02001e14(v,count,*target_020b68d0(&a,1));target_020b68d0(&b,1);target_020a8c64(v->data+v->size,(other->data),(count)*4);v->size+=(count);}return v;}