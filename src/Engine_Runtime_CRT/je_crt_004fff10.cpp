// Function: je_crt_004fff10
// Address:  0x004fff10 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:28:40.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fff10
/*
 * Notes:
 * CTrackedEventListener::~CTrackedEventListener is the compiler-generated destructor of a polymorphic listener class in Engine_Runtime_CRT.cpp, invoked by its scalar deleting destructor thunk at 0x004ffef0. It unregisters an embedded weak-pointer member at offset +0x1C from its tracked subject before restoring the base class vtable.
 * 
 * Parameters and layout: uses __thiscall with the CTrackedEventListener pointer in ECX and zero stack arguments. Offset +0x00 holds the polymorphic vtable pointer inherited from CEventListenerBase, followed by 0x18 bytes of listener fields and a 4-byte CWeakPtr member (m_pSubject) at +0x1C holding a CTrackedSubject* pointer. Inside CTrackedSubject, offset +0x04 holds the CWeakPtrList observer registry whose Remove method (0x0042157e) takes a CWeakPtr* const& parameter.
 * 
 * Algorithm and invariants: loads m_pSubject.m_pTarget from [esi+0x1C]. If non-null, it passes the address of the embedded CWeakPtr (&m_pSubject, stored in a 4-byte local temporary) to m_pTarget->m_observerList.Remove(pSelf) to detach the weak reference. Regardless of whether m_pTarget was null, it then writes the base CEventListenerBase vtable pointer (0x006e8be8) into [esi].
 * 
 * Codegen: compiled as a 40-byte __thiscall without SEH overhead (Remove is non-throwing). Because the destructor is compiler-generated with no user body, MSVC 7.1 omits the redundant derived-vtable store at entry, reserves 4 bytes via PUSH ECX for the const-ref temporary, and emits only the inlined ~CWeakPtr unregister sequence followed by the base vtable write.
 */

#include "je_common.h"

class CWeakPtr;

class CWeakPtrList {
public:
    void Remove(CWeakPtr* const& rpObserver) throw();
};

struct CTrackedSubject {
    uint32_t m_nHeader;
    CWeakPtrList m_observerList;
};

class CWeakPtr {
public:
    CTrackedSubject* m_pTarget;

    ~CWeakPtr() {
        if (m_pTarget != 0) {
            CWeakPtr* pSelf = this;
            m_pTarget->m_observerList.Remove(pSelf);
        }
    }
};

class CEventListenerBase {
public:
    virtual ~CEventListenerBase() {}
};

class CTrackedEventListener : public CEventListenerBase {
public:
    uint8_t m_pad04[0x18];
    CWeakPtr m_pSubject;

    CTrackedEventListener();
};

CTrackedEventListener::CTrackedEventListener() {
}
