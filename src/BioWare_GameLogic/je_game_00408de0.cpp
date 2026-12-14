// Function: je_game_00408de0
// Address:  0x00408de0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:39:16.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408de0
/*
 * Notes:
 * Role & Subsystem:
 * Value-returning string property getter (CGameObject::GetTag) in the BioWare Aurora game logic subsystem (BioWare_GameLogic.cpp). Returns a deep copy of the game object's embedded CExoString member located at offset +0x98.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGameObject instance.
 *   - Offset +0x98 (m_sTag): Embedded CExoString member (modeled as CGameString with char* m_sString and uint32_t m_nBufferLength) holding the object's string tag/identifier.
 * - Hidden return-value storage ([esp+0x4] on entry): Caller-allocated uninitialized CExoString buffer populated in place and returned in EAX per the x86 MSVC __thiscall non-POD return ABI.
 * 
 * Algorithm & Side Effects:
 * Constructs a copy of this->m_sTag into the caller's hidden return slot by calling the CExoString copy constructor (0x653540) with this = hidden_ret and src = (this + 0x98), then returns the hidden return pointer in EAX.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /EHsc) reserves a 4-byte stack slot (push ecx) and clears it to 0 (mov DWORD PTR [esp+0x8], 0) for its return-object construction tracking flag because CGameString declares a non-trivial copy constructor and a non-throwing destructor (~CGameString() throw()), emitting no SEH fs:[0] frame.
 */

class CGameString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CGameString(const CGameString& other);
    ~CGameString() throw();
};

class CGameObject {
public:
    unsigned char m_pad00[0x98];
    CGameString m_sTag;

    CGameString GetTag();
};

CGameString CGameObject::GetTag() {
    return m_sTag;
}
