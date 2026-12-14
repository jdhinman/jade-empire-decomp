// Function: je_crt_0051b590
// Address:  0x0051b590 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:42:54.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b590
/*
 * Notes:
 * Non-deleting virtual destructor for a polymorphic Aurora runtime object (CNWActionDescriptor::~CNWActionDescriptor, Engine_Runtime_CRT.cpp) that resets the object's vtable pointer and destroys its embedded CExoString member at offset 0x1c.
 * 
 * Parameters & ABI:
 * - __thiscall member destructor taking `this` in ECX with 0 stack arguments.
 * - Invoked by the compiler-generated scalar deleting destructor at vtable slot 0 (0x0051b5c0).
 * 
 * Struct Layout & Fields:
 * - Offset 0x00: vtable pointer (set to 0x006f6a68 on destructor entry).
 * - Offset 0x04..0x1b: 24 bytes of base/scalar member fields requiring no explicit destruction.
 * - Offset 0x1c: embedded CExoString member (8 bytes: char* m_sString, uint32_t m_nBufferLength).
 * 
 * Algorithm & Codegen Notes:
 * - Writes the class vtable pointer to [ecx], offsets ECX by +0x1c to address the embedded CExoString field, and tail-calls CExoString::~CExoString (0x005a1a50) via jmp without frame setup or SEH registration.
 */

class CExoStringData {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    ~CExoStringData();
};

class CNWActionDescriptor {
public:
    unsigned char m_pad04[0x18];
    CExoStringData m_sTag;
    virtual ~CNWActionDescriptor();
};

CNWActionDescriptor::~CNWActionDescriptor() {
}
