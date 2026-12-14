// Function: je_crt_004e3750
// Address:  0x004e3750 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:28:06.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3750
/*
 * Notes:
 * By-value `CExoString` getter in `Engine_Runtime_CRT.cpp` (`CExoResourceNameHolder::GetName`) that copy-constructs a `CExoString` member located at offset +0xc into the caller-allocated return slot.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall with hidden struct-return (sret) pointer: `this` is passed in ECX, and the caller-allocated `CExoString` destination address is passed on the stack at `[esp+0x4]` on entry, cleaned up by callee (`ret 0x4`).
 * - Returns the sret destination pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Reserves 4 bytes on the stack (`push ecx`) for MSVC's hidden return-value construction-state flag and saves ESI.
 * 2. Loads the sret destination pointer from `[esp+0xc]` into ESI.
 * 3. Advances ECX by +0xc to obtain `&this->m_sName`, pushes it as the `const CExoString&` argument, sets `this` in ECX to ESI (the sret buffer), initializes the hidden flag at `[esp+0x8]` to 0, and invokes `CExoString::CExoString(const CExoString&)`.
 * 4. Returns the sret pointer in EAX, restores ESI and the 4-byte local slot, and cleans the sret stack argument (`ret 0x4`).
 * 
 * Edge cases and codegen notes:
 * - Because `CExoString` has both a non-trivial copy constructor and a non-trivial destructor under `/EHsc`, MSVC 7.1 `/O2` emits the 4-byte construction-tracking flag (`push ecx` + `mov dword ptr [esp+0x8], 0`) even though no unwind handler is needed, yielding an exact 32-byte, 12-instruction match (`stack_delta=0`).
 */

class CExoString {
public:
    CExoString(const CExoString& sOther);
    ~CExoString();
    char* m_sString;
    unsigned int m_nBufferLength;
};

class CExoResourceNameHolder {
public:
    unsigned char m_pad00[0xc];
    CExoString m_sName;

    CExoString GetName() const;
};

CExoString CExoResourceNameHolder::GetName() const {
    return m_sName;
}
