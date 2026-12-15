// Function: je_res_00659d70
// Address:  0x00659d70 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:08:49.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00659d70
/*
 * Notes:
 * CResourceEntry::CResourceEntry is a compiler-synthesized or empty-bodied default constructor (BioWare Aurora resource/scripting subsystem, VA 0x00659d70, 15 bytes) that constructs an embedded CExoString member at offset +0x04 and returns the constructed instance pointer.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to uninitialized CResourceEntry storage.
 * - Offset +0x00: 4-byte scalar field m_nResourceId (left uninitialized by the default constructor).
 * - Offset +0x04: embedded CExoString member m_sName, default-constructed via 0x00653480 (which zeroes its string pointer and buffer length fields).
 * - Return (EAX): `this` pointer, per MSVC __thiscall constructor ABI.
 * 
 * Algorithm & Side Effects:
 * Preserves ESI, saves `this` in ESI, computes `&this->m_sName` (`lea ecx, [esi+4]`), invokes `CExoString::CExoString()` (0x00653480), restores `this` into EAX, pops ESI, and returns.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, because only one non-trivial member requires construction and no base class or subsequent member can throw after it, no SEH frame is generated; the constructor compiles to 7 instructions / 15 bytes (`push esi; mov esi, ecx; lea ecx, [esi+4]; call rel32; mov eax, esi; pop esi; ret`).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString();
};

class CResourceEntry {
public:
    int m_nResourceId;
    CExoString m_sName;

    CResourceEntry();
};

CResourceEntry::CResourceEntry() {
}
