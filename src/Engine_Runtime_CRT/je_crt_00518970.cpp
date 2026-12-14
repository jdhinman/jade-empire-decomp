// Function: je_crt_00518970
// Address:  0x00518970 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:13.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518970
/*
 * Notes:
 * Role & Subsystem:
 * Value-returning string property getter (CGuiElement::GetName) in the BioWare Aurora engine UI/runtime subsystem (Engine_Runtime_CRT.cpp). Returns a deep copy of the object's internal CExoString member located at offset +0x3c.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGuiElement object.
 *   - Offset +0x3c (m_sName): Embedded CExoString member (modeled as CGameString with char* m_sString and uint32_t m_nBufferLength) holding the element's string identifier/label.
 * - Hidden return-value storage ([esp+0x4] on entry): Caller-allocated uninitialized CExoString buffer where the returned copy is constructed in place; its address is returned in EAX per the x86 MSVC __thiscall hidden-return ABI.
 * 
 * Algorithm & Side Effects:
 * Constructs a copy of this->m_sName into the caller's hidden return slot by invoking the CExoString copy constructor (0x653540) with this = hidden_ret and src = (this + 0x3c), then returns the hidden return pointer in EAX.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /EHsc) reserves a 4-byte stack slot (push ecx) and initializes it to 0 (mov DWORD PTR [esp+0x8], 0) for its return-object initialization tracking bitmask because CGameString declares a non-trivial copy constructor and a non-throwing destructor (~CGameString() throw()), which avoids emitting an SEH fs:[0] frame while preserving the exact 12-instruction sequence.
 */

class CGameString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CGameString(const CGameString& other);
    ~CGameString() throw();
};

class CGuiElement {
public:
    unsigned char m_pad00[0x3c];
    CGameString m_sName;

    CGameString GetName();
};

CGameString CGuiElement::GetName() {
    return m_sName;
}
