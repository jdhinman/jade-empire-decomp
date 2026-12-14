// Function: je_crt_005188c0
// Address:  0x005188c0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:42:43.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005188c0
/*
 * Notes:
 * Non-deleting virtual destructor for a polymorphic Aurora runtime object (CNWEventEntry::~CNWEventEntry, Engine_Runtime_CRT.cpp) that resets the object's vtable pointer and destroys its embedded CExoString member at offset 0x18.
 * 
 * Parameters & ABI:
 * - __thiscall member destructor taking `this` in ECX with 0 stack arguments.
 * - Called by the compiler-generated scalar deleting destructor (vtable slot 0 at 0x00518910).
 * 
 * Struct Layout & Fields:
 * - Offset 0x00: vtable pointer (set to the class's own vtable 0x006f62f0 on destructor entry).
 * - Offset 0x04..0x17: 20 bytes of base/scalar member fields requiring no explicit destruction.
 * - Offset 0x18: embedded CExoString member (8 bytes: char* m_sString, uint32_t m_nBufferLength).
 * 
 * Algorithm & Codegen Notes:
 * - Writes the class vtable pointer to [ecx], adjusts `this` by +0x18 to point to the embedded CExoString subobject, and tail-calls CExoString::~CExoString (0x005a1a50) via jmp without pushing a stack frame or SEH handler.
 */

class CExoStringData {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    ~CExoStringData();
};

class CNWEventEntry {
public:
    unsigned char m_pad04[0x14];
    CExoStringData m_sName;
    virtual ~CNWEventEntry();
};

CNWEventEntry::~CNWEventEntry() {
}
