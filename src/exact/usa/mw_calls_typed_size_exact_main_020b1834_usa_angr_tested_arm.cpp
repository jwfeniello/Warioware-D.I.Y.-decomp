#pragma exceptions on
#pragma optimize_for_size off
struct RefCounted;
extern "C" void target_020b1f78(RefCounted *p);
struct Holder { int field_0; RefCounted *field_4; };
extern "C" Holder *main_020b1834_usa_angr(Holder *a0) throw()
{
    if (a0->field_4)
        target_020b1f78(a0->field_4);
    return a0;
}

