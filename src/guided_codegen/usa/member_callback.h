#ifndef DIY_MEMBER_CALLBACK_H
#define DIY_MEMBER_CALLBACK_H

// Raw representation of a CodeWarrior pointer to a member function.
union MemberCallbackRecord {
  struct {
    int functionAddress, encodedThisAdjustment;
  };
  int words[2];
};

#endif
