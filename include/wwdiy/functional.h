#ifndef WWDIY_FUNCTIONAL_H
#define WWDIY_FUNCTIONAL_H

// The two pieces of the C++ library the game's code inlines: calling a member
// function on every element of an array,
//   std::for_each(first, last, std::mem_fun_ref(&T::Method));
// CodeWarrior's compiled form (the member pointer kept twice on the stack, a
// test before the loop) only comes from these definitions.

#pragma always_inline on

namespace std {

template <class T> struct mem_fun_ref_t {
  void (T::*method)();
  explicit mem_fun_ref_t(void (T::*m)()) : method(m) {}
  void operator()(T &object) const { (object.*method)(); }
};

template <class T> inline mem_fun_ref_t<T> mem_fun_ref(void (T::*method)()) { return mem_fun_ref_t<T>(method); }

template <class Iterator, class Function> inline Function for_each(Iterator first, Iterator last, Function function) {
  if (first != last)
    do {
      function(*first);
      ++first;
    } while (first != last);
  return function;
}

}  // namespace std

#endif
