// Function: je_crt_00478400
// Address:  0x00478400 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:26.655Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478400
/*
 * Notes:
 * Subsystem & Role:
 * Resource wrapper default constructor CScriptResource::CScriptResource in the game resource layer. Invokes the base class CExoResBase default constructor (0x006554A0), installs the CScriptResource vtable (0x006EA9D0) at offset +0x00, and initializes the script data pointer at offset +0x28 to NULL.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CScriptResource* newly allocated object (size >= 0x2C).
 * - +0x00: vtable pointer overwritten with CScriptResource::vftable (0x006EA9D0).
 * - +0x28: void* m_pScriptData initialized to 0.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and calls base constructor CExoResBase::CExoResBase().
 * 2. Sets this->__vftable = CScriptResource::vftable and m_pScriptData = NULL.
 * 3. Returns this in EAX per C++ __thiscall constructor ABI.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the standard 8-instruction derived constructor sequence with ESI preservation and no SEH frame because CExoResBase has no throwing sub-objects in this TU.
 */

class CExoResBase {
public:
    unsigned char m_pad04[0x24];
    CExoResBase();
    virtual ~CExoResBase();
};

class CScriptResource : public CExoResBase {
public:
    void* m_pScriptData;
    CScriptResource();
    virtual ~CScriptResource();
};

CScriptResource::CScriptResource() {
    m_pScriptData = 0;
}
