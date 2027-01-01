// Function: je_crt_004593a0
// Address:  0x004593a0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:48.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004593a0
/*
 * Notes:
 * Small thiscall helper that runs a scoped guard around the current object. A 4-byte local object is default-constructed, which writes its vtable pointer, then Attach is invoked with the host this pointer so the guard can register or lock the host. When Attach returns, the guard destructor runs and undoes that registration. If Attach throws, the EH runtime still destroys the guard because the local was fully constructed. The host object itself is not modified directly by this wrapper; all side effects live in Attach and the guard destructor. Callers use this as a convenience entry that does not require the caller to declare the guard. Modders hooking the guard constructor or destructor must keep the 4-byte size, because the local occupies the EH this-spill slot. The method takes no stack arguments and returns with plain ret.
 */

class CLocalGuard {
public:
    CLocalGuard();
    void Attach(void* pOwner);
    ~CLocalGuard();
    void* m_vptr;
};

class CGuardHost {
public:
    void RunGuard();
};

void CGuardHost::RunGuard() {
    CLocalGuard guard;
    guard.Attach(this);
}
