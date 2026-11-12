// Owning pointer laid out like VC6's std::auto_ptr ({bool _Owns; T* _Ptr;}).
// The toolchain copy has no STL headers, so this mirrors <memory>'s version.
#ifndef AUTOPTR_HPP
#define AUTOPTR_HPP

template<class T>
class CAutoPtr
{
public:
    explicit CAutoPtr(T* p = 0) : m_bOwns(p != 0), m_pPtr(p) {}
    ~CAutoPtr() { if (m_bOwns) delete m_pPtr; }

    T* Get() const throw() { return m_pPtr; }
    T* operator->() const throw() { return m_pPtr; }

    bool m_bOwns;
    T* m_pPtr;
};

#endif
