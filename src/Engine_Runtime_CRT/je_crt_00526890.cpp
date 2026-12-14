// Function: je_crt_00526890
// Address:  0x00526890 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:05.211Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526890
/*
 * Notes:
 * Non-deleting virtual destructor for a polymorphic Aurora runtime object (CNWScriptNode::~CNWScriptNode, Engine_Runtime_CRT.cpp) that resets the object's vtable pointer and destroys its embedded member subobject at offset 0x14.
 * 
 * Parameters & ABI:
 * - __thiscall member destructor taking `this` in ECX with 0 stack arguments.
 * - Invoked by the compiler-generated scalar deleting destructor at vtable slot 0 (0x005268b0).
 * 
 * Struct Layout & Fields:
 * - Offset 0x00: vtable pointer (set to 0x006f7d58 on destructor entry).
 * - Offset 0x04..0x13: 16 bytes of base/scalar fields requiring no explicit destruction.
 * - Offset 0x14: embedded non-trivial subobject (destroyed via tail-call to 0x0052aab0).
 * 
 * Algorithm & Codegen Notes:
 * - Writes the class vtable pointer to [ecx], offsets ECX by +0x14 to address the member subobject, and tail-calls its destructor (0x0052aab0) via jmp without frame setup or SEH registration.
 */

class CNWSubResource {
public:
    ~CNWSubResource();
};

class CNWScriptNode {
public:
    unsigned char m_pad04[0x10];
    CNWSubResource m_subResource;
    virtual ~CNWScriptNode();
};

CNWScriptNode::~CNWScriptNode() {
}
