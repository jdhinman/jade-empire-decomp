// Function: je_crt_00479a10
// Address:  0x00479a10 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:27:56.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479a10
/*
 * Notes:
 * CAnimNodeInstance::GetCurrentTrackName (Engine_Runtime_CRT.cpp) is a forwarding accessor on an Aurora/Odyssey animation/model node wrapper that returns the active track name as a by-value CExoString. It is called through a virtual-accessor wrapper in the model/game-object subsystem whenever higher-level code queries the currently playing animation track name.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CAnimNodeInstance object.
 * - Hidden return slot (stack +0x4, CExoString*): caller-allocated destination storage for the returned CExoString (x86 MSVC __thiscall struct-return ABI; also returned in EAX).
 * - `m_pTrackController` (+0x74, CAnimTrackController*): optional sub-controller managing the indexed animation track array (each entry 0x84 bytes, storing its CExoString name at +0x60).
 * 
 * Algorithm & Edge Cases:
 * - Loads `m_pTrackController` from `this + 0x74`.
 * - If non-null, forwards the hidden return slot directly to `m_pTrackController->GetCurrentTrackName()` and returns the initialized slot pointer in EAX.
 * - If null, constructs an empty `CExoString("")` in place inside the hidden return slot via `CExoString::CExoString(const char*)` and returns the slot pointer in EAX.
 * 
 * Compiler Codegen:
 * - Because `CExoString` declares a non-trivial destructor and the function returns by value from two separate return statements, MSVC 7.1 (/O2 /Oy /EHsc) reserves a 4-byte stack slot (`push ecx`) initialized to zero (`mov DWORD PTR [esp+0x4], 0x0`) as its internal return-value construction flag, without needing an SEH (`fs:[0]`) frame since no local destructible temporaries live across calls.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoString(const char* sSource);
    ~CExoString();
};

class CAnimTrackController {
public:
    CExoString GetCurrentTrackName();
};

class CAnimNodeInstance {
public:
    unsigned char m_pad000[0x74];
    CAnimTrackController* m_pTrackController;

    CExoString GetCurrentTrackName();
};

CExoString CAnimNodeInstance::GetCurrentTrackName() {
    if (m_pTrackController) {
        return m_pTrackController->GetCurrentTrackName();
    }
    return CExoString("");
}
