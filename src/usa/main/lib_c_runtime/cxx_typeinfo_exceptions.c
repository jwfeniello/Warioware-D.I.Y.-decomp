#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define DestructTypeInfo_call target_020b607c
#define DestructClassTypeInfoBase_call target_020b60e0

extern void OperatorDelete_02002878(void *memory);

/* The end of the float addition: 0x7FFFFFFF is "not a number". */
u32 ReturnFloatNan(void) {
    return 0x7FFFFFFF;
}

/* Start-up of the floating point library; nothing to do. */
void _fp_init(void) {
}

int __close_console(void) {
    return 0;
}

/* ---- C++ library: std::bad_exception ---- */

void DestructBadException(void) {
}

void *DeleteBadException(void *exception) {
    OperatorDelete_02002878(exception);
    return exception;
}

extern const char gBadExceptionText[];

/* what() */
const char *GetBadExceptionText(void) {
    return gBadExceptionText;
}

/* ---- C++ library: the kinds of type information ----
 * __class_type_info for classes without a base, __si_class_type_info for those
 * with one and __vmi_class_type_info for the rest. "Destruct" is slot 0 of the
 * vtable, "Delete", which frees the object too, slot 1. */

void DestructTypeInfo_call(void);

/* std::type_info, the base of them. */
void DestructTypeInfo(void) {
}

void *DestructClassTypeInfo(void *type) {
    DestructTypeInfo_call();
    return type;
}

void *DeleteClassTypeInfo(void *type) {
    DestructTypeInfo_call();
    OperatorDelete_02002878(type);
    return type;
}

void *DestructClassTypeInfoBase_call(void *type);

void *DestructClassTypeInfoBase(void *type) {
    DestructTypeInfo_call();
    return type;
}

void *DestructSiClassTypeInfo(void *type) {
    DestructClassTypeInfoBase_call(type);
    return type;
}

void *DeleteSiClassTypeInfo(void *type) {
    DestructClassTypeInfoBase_call(type);
    OperatorDelete_02002878(type);
    return type;
}

void *DestructVmiClassTypeInfo(void *type) {
    DestructClassTypeInfoBase_call(type);
    return type;
}

void *DeleteVmiClassTypeInfo(void *type) {
    DestructClassTypeInfoBase_call(type);
    OperatorDelete_02002878(type);
    return type;
}
