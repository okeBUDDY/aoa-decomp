#ifndef KEYNOTIFY_HPP
#define KEYNOTIFY_HPP

class CKeyInfo;

// What a key action calls when one of its keys goes down or up.
class IKeyNotify
{
public:
    virtual void OnKeyDown(CKeyInfo* pcKey) {}        // slot 0
    virtual void OnKeyUp(CKeyInfo* pcKey) {}          // slot 1
};

#endif
