// Function: je_res_00660620
// Address:  0x00660620 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:45.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660620
/*
 * Notes:
 * Non-deleting virtual destructor for a polymorphic resource-subsystem object (CResPathEntry::~CResPathEntry) that resets its vtable pointer and destroys its embedded CExoString member at offset 0x04.
 * 
 * Parameters & ABI:
 * - __thiscall member destructor taking `this` in ECX with 0 stack arguments.
 * - Invoked by the compiler-generated scalar deleting destructor at vtable slot 0 (0x006619d0).
 * 
 * Struct Layout & Fields:
 * - Offset 0x00: vtable pointer (set to 0x00710dbc on destructor entry).
 * - Offset 0x04: embedded CExoString member (8 bytes: char* m_sString, uint32_t m_nBufferLength).
 * 
 * Algorithm & Codegen Notes:
 * - Writes the class vtable pointer to [ecx], increments ECX by +0x04 to address the embedded CExoString field, and tail-calls CExoString::~CExoString (0x005a1a50) via jmp without frame setup or SEH registration.
 */

class CExoStringData {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    ~CExoStringData();
};

class CResPathEntry {
public:
    CExoStringData m_sPath;
    virtual ~CResPathEntry();
};

CResPathEntry::~CResPathEntry() {
}
