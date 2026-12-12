/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroyExceptionHolder main_020b1834_usa_angr
#define ReleaseRefAndDestroy target_020b1f78
/* NAMES END */
#pragma exceptions on
#pragma optimize_for_size off
struct RefCounted;
extern "C" void ReleaseRefAndDestroy(RefCounted *p);
struct Holder { int field_0; RefCounted *field_4; };
extern "C" Holder *DestroyExceptionHolder(Holder *a0) throw()
{
    if (a0->field_4)
        ReleaseRefAndDestroy(a0->field_4);
    return a0;
}

