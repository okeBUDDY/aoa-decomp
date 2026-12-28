// Objects that count their users, and the pointers that do the counting
// (2.9.2 only; no name of these classes is in the exe).
#ifndef REFPTR_HPP
#define REFPTR_HPP

// An object that goes away with its last user.
// VTABLE: AOA_2_9_2 0x59E7F0
class CRefCounted {
 public:
  CRefCounted() : m_iRefs(0) {}
  virtual ~CRefCounted() = 0;

  void AddRef() { m_iRefs++; }
  void Release() {
    if (m_iRefs > 0) {
      m_iRefs--;
      if (m_iRefs == 0) delete this;
    }
  }

 private:
  int m_iRefs;  // +0x04
};

inline CRefCounted::~CRefCounted() {}

// A pointer that is one of the users.
template <class T>
class CRefPtr {
 public:
  CRefPtr(T* pcObject = NULL) : m_pcObject(pcObject) {
    if (m_pcObject) m_pcObject->AddRef();
  }
  CRefPtr(const CRefPtr<T>& rcOther) : m_pcObject(rcOther.m_pcObject) {
    if (m_pcObject) m_pcObject->AddRef();
  }
  virtual ~CRefPtr() {
    if (m_pcObject) m_pcObject->Release();
  }
  CRefPtr<T>& operator=(const CRefPtr<T>& rcOther) {
    if (m_pcObject != rcOther.m_pcObject) {
      T* pcOld = m_pcObject;
      m_pcObject = rcOther.m_pcObject;
      if (m_pcObject) m_pcObject->AddRef();
      if (pcOld) pcOld->Release();
    }
    return *this;
  }

  T* Get() const { return m_pcObject; }
  T* operator->() const { return m_pcObject; }

 private:
  T* m_pcObject;  // +0x04
};

#endif
