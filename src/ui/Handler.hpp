#pragma once

// Holder types adapted from Kamek (MIT, Copyright (c) 2013-2026 Ash Wolf and
// Kamek contributors).

#include <rk_types.h>

namespace UI {

// A member function bound to an object. The game passes these around to report
// button presses, page events and so on.

template <typename Ret> struct PtmfHolderBase_0A {
  virtual Ret operator()() const = 0;
};

template <class Subject, typename Ret>
struct PtmfHolder_0A : PtmfHolderBase_0A<Ret> {
  typedef Ret (Subject::*Function)();

  PtmfHolder_0A() {}
  PtmfHolder_0A(Subject* subject, Function function)
      : mSubject(subject), mFunction(function) {}
  virtual Ret operator()() const { return (mSubject->*mFunction)(); }

  Subject* mSubject;
  Function mFunction;
  PTMF_PADDING(mFunction)
};

template <typename Ret, typename A1> struct PtmfHolderBase_1A {
  virtual Ret operator()(A1 a1) const = 0;
};

template <class Subject, typename Ret, typename A1>
struct PtmfHolder_1A : PtmfHolderBase_1A<Ret, A1> {
  typedef Ret (Subject::*Function)(A1);

  PtmfHolder_1A() {}
  PtmfHolder_1A(Subject* subject, Function function)
      : mSubject(subject), mFunction(function) {}
  virtual Ret operator()(A1 a1) const { return (mSubject->*mFunction)(a1); }

  Subject* mSubject;
  Function mFunction;
  PTMF_PADDING(mFunction)
};

template <typename Ret, typename A1, typename A2> struct PtmfHolderBase_2A {
  virtual Ret operator()(A1 a1, A2 a2) const = 0;
};

template <class Subject, typename Ret, typename A1, typename A2>
struct PtmfHolder_2A : PtmfHolderBase_2A<Ret, A1, A2> {
  typedef Ret (Subject::*Function)(A1, A2);

  PtmfHolder_2A() {}
  PtmfHolder_2A(Subject* subject, Function function)
      : mSubject(subject), mFunction(function) {}
  virtual Ret operator()(A1 a1, A2 a2) const {
    return (mSubject->*mFunction)(a1, a2);
  }

  Subject* mSubject;
  Function mFunction;
  PTMF_PADDING(mFunction)
};

template <typename Ret, typename A1, typename A2, typename A3>
struct PtmfHolderBase_3A {
  virtual Ret operator()(A1 a1, A2 a2, A3 a3) const = 0;
};

template <class Subject, typename Ret, typename A1, typename A2, typename A3>
struct PtmfHolder_3A : PtmfHolderBase_3A<Ret, A1, A2, A3> {
  typedef Ret (Subject::*Function)(A1, A2, A3);

  PtmfHolder_3A() {}
  PtmfHolder_3A(Subject* subject, Function function)
      : mSubject(subject), mFunction(function) {}
  virtual Ret operator()(A1 a1, A2 a2, A3 a3) const {
    return (mSubject->*mFunction)(a1, a2, a3);
  }

  Subject* mSubject;
  Function mFunction;
  PTMF_PADDING(mFunction)
};

} // namespace UI
