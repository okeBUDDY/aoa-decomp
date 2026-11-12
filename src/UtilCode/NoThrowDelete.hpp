// A no-throw global operator delete declaration.
//
// Some game objs were compiled with a `throw()` operator delete in scope and
// some were not, and it changes the code: with it, VC6 drops the EH state
// stores in front of inlined destructors that only call delete (CStr), which
// is what the exe shows in e.g. InitInstance and LoadLoginInfo. Without it,
// every such destructor gets a `mov [ebp-state], n` first, which is what
// UtilCode and other objs show. Which original header carried it is unknown,
// so the objs that need it include this file directly.
#ifndef NOTHROWDELETE_HPP
#define NOTHROWDELETE_HPP

void __cdecl operator delete(void* p) throw();

#endif
