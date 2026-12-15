// Function: je_res_0069b2d0
// Address:  0x0069b2d0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:21:26.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b2d0
/*
 * Notes:
 * CResObjectHolder::ClearResRef releases the currently loaded resource managed by an Aurora resource holder object and resets its resource reference to an empty CResRef in Resource_Scripting.cpp.
 * 
 * Calling convention and layout: __thiscall member function taking `this` (CResObjectHolder*) in ECX with no stack parameters, returning a boolean integer (0 or 1) in EAX. The object stores a `CResHelper* m_pResourceHelper` pointer at offset +0x08 and an `int m_bResourceLoaded` flag/state at offset +0x1C. `CResHelper` exposes a virtual `ReleaseResource()` method at vtable slot 6 (offset +0x18).
 * 
 * Algorithm and invariants: Checks `m_bResourceLoaded` at `[this+0x1C]`. If zero, returns 0 immediately without touching `m_pResourceHelper`. Otherwise invokes the virtual `ReleaseResource()` on `m_pResourceHelper`, clears `m_bResourceLoaded` to 0, constructs a 16-byte stack-local empty `CResRef("")` via `CResRef::CResRef(const char*)` (0x656C00), calls `this->SetResRef(emptyRef, 0)` (0x69AF40), and returns 1. Assumes `m_pResourceHelper` is non-NULL whenever `m_bResourceLoaded` is non-zero.
 * 
 * Codegen details: Under MSVC 7.1 /O2, a 16-byte stack frame (`sub esp, 0x10`) is allocated up front for the local `CResRef` with no `/GS` security cookie (the 16-byte ResRef payload is treated as non-char-buffer storage) and no SEH frame (trivial destructor). `this` is preserved in ESI, and `mov DWORD PTR [esi+0x1c], 0` is scheduled between `lea ecx, [esp+0x8]` and `call CResRef::CResRef`.
 */

class CResRef {
public:
    unsigned int m_nWords[4];

    CResRef(const char* szName);
};

class CResHelper {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void ReleaseResource();
};

class CResObjectHolder {
public:
    unsigned char m_pad00[0x08];
    CResHelper* m_pResourceHelper;
    unsigned char m_pad0c[0x10];
    int m_bResourceLoaded;

    void SetResRef(const CResRef& resRef, int bAutoRequest);
    int ClearResRef();
};

int CResObjectHolder::ClearResRef() {
    if (m_bResourceLoaded == 0) {
        return 0;
    }
    m_pResourceHelper->ReleaseResource();
    m_bResourceLoaded = 0;
    CResRef emptyRef("");
    SetResRef(emptyRef, 0);
    return 1;
}
