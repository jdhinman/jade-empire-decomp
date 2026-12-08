// Function: je_res_0069b0a0
// Address:  0x0069b0a0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:51:45.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b0a0
/*
 * Notes:
 * CWrapper is a small reference-tracked resource wrapper from Resource_Scripting.cpp. Layout: vptr at +0x00, a registration token at +0x04, and a pointer to a reference-counted CObject at +0x08. The destructor body runs only when the +0x08 pointer is non-null: it reinstalls the CWrapper vtable, then, if the +0x04 token is present, calls CObject::Unregister() (a non-virtual member that removes the object from the global registry at ds:0x76ad7c) and clears the token. It then calls CRegistry::Release(CObject*) on the same global registry; Release decrements the reference count at CObject+0x1c and returns non-zero while references remain. When Release returns zero the object is deleted through its virtual deleting destructor (vtable slot 0 with deleting flag 1) and the member is nulled. Finally the compiler-generated scalar deleting destructor tail frees `this` with operator delete when bit 0 of the flags argument is set, and returns the object pointer. Matching detail: keep CObject's destructor declared but out-of-line, otherwise MSVC inlines the empty destructor and emits a direct operator delete call instead of the virtual `push 1 / call [edx]` sequence.
 */

// Resource_Scripting: deleting destructor of a registered resource wrapper.

struct CRegistry {
    int Release(void* p);
};

struct CObject {
    void Unregister();
    virtual ~CObject();
};

struct CWrapper {
    virtual ~CWrapper();
    void* m_p4;
    CObject* m_p8;
};

extern CRegistry* g_pRegistry;

CWrapper::~CWrapper()
{
    if (m_p8) {
        if (m_p4) {
            m_p8->Unregister();
            m_p4 = 0;
        }
        if (g_pRegistry->Release(m_p8) == 0) {
            delete m_p8;
            m_p8 = 0;
        }
    }
}
