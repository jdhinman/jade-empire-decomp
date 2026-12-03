// Function: je_crt_00408770
// Address:  0x00408770 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:31:01.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00408770
/*
 * Notes:
 * Verified reconstruction (scalar deleting destructor pattern lane, Jade Empire special edition). The frame push esi / mov esi,ecx / call body / test BYTE PTR [esp+8],1 / je epilogue / push esi + call free + add esp,4 / mov eax,esi / pop esi / ret 4 is the Microsoft scalar deleting destructor shape: a thiscall member receiving a one-byte delete-flag stack argument (hence ret 4 self-cleanup), invoking the real destructor body first, then freeing the object only when flag bit 0 is set through a cdecl free (the caller-side add esp,4 proves the callee does not self-clean). Because C2 rejects destructors with parameters (C2524 destructors must have a void parameter list), the flag-taking symbol must be spelled as a plain member function returning the this pointer, not as ~T(byte); the destructor itself is invoked via this->~T() which emits the direct relative call seen first (a virtual body would emit a vtable indirect fetch). The trailing mov eax,esi before pop esi is the returning-this contract callers rely on to reuse the freed pointer. The je-polarity of the flag test comes from the plain (flags & 1) positive form with the free block after the jump, keeping the hot fallthrough on the no-free path. Final submission turn reported FULL_TU_MATCH with an empty structural diff; the winning blob id is recorded in the local pattern-lane ledger.
 */

extern "C" void je_free(void* ptr);
struct DtorObj
{
    void destruct(void);
    void* del(unsigned char flags);
};
void* DtorObj::del(unsigned char flags)
{
    this->destruct();
    if (flags & 1)
        je_free(this);
    return this;
}
