// Function: je_game_00408ea0
// Address:  0x00408ea0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:40:00.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408ea0
/*
 * Notes:
 * Subsystem & Role:
 * CAppLoadRequest::GetModuleName() is a member accessor in the Jade Empire application/game-logic layer (called from CAppBase::ProcessLoadRequest in cappbase.cpp, which dispatches pending module and save-game load requests stored at offset 0xeb94 of the application base object). It retrieves a copy of the target module or save-game name string associated with the active load request.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX) with hidden return-value pointer (sret) passed as the sole stack parameter at [esp+0x4] on entry; callee cleans 4 bytes (ret 0x4) and returns the sret pointer in EAX.
 * - CAppLoadRequest layout: holds a CExoString member (m_sModuleName) at byte offset 0xa0.
 * - CExoString layout: 12-byte BioWare Aurora string type containing char* m_sString (+0x00), unsigned int m_nBufferLength (+0x04), and int m_nAllocTag (+0x08), with an out-of-line copy constructor and destructor.
 * 
 * Algorithm & Side Effects:
 * Computes the address of this->m_sModuleName (this + 0xa0) and invokes CExoString::CExoString(const CExoString&) directly into the caller-provided return slot, then returns the sret pointer in EAX. No fields on this are modified; heap allocation occurs inside the CExoString copy constructor when the source string is non-empty.
 * 
 * Compiler Codegen Notes:
 * Because CExoString declares a non-trivial destructor and is returned by value under /EHsc, MSVC 7.1 reserves a 4-byte local stack slot via push ecx and initializes it to 0 (mov dword ptr [esp+0x8], 0) for its internal return-object construction bitmask, even though no local unwindable objects exist and therefore no SEH fs:[0] frame is emitted.
 */

class CExoString {
public:
    CExoString(const CExoString& sSource);
    ~CExoString();

    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;
};

class CAppLoadRequest {
public:
    CExoString GetModuleName();

    unsigned char m_pad00[0xa0];
    CExoString m_sModuleName;
};

CExoString CAppLoadRequest::GetModuleName() {
    return m_sModuleName;
}
