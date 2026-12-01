#ifndef WWDIY_ASSERT_H
#define WWDIY_ASSERT_H
void __msl_assertion_failed(const char *,const char *,const char *,int);
#ifdef NDEBUG
#define assert(expr) ((void)0)
#else
void __assertion_failed(const char *, const char *, int);
#define assert(expr) ((expr) ? (void)0 : __assertion_failed(#expr, __FILE__, __LINE__))
#endif
#endif
