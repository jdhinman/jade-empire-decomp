// Function: je_render_005e3f50
// Address:  0x005e3f50 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:31.334Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e3f50
/*
 * Notes:
 * Purpose: je_render_005e3f50 (sub_005e3f50 in Aurora_Renderer_D3D9.cpp) is a D3D9 renderer factory method that allocates and initializes a 108-byte (0x6c) polymorphic render object bound to the calling AuroraRendererD3D9 instance, invokes its post-construction Initialize() virtual hook at vtable offset 0xbc (slot 47), and returns the object pointer in EAX.
 * 
 * Object Layout & Offsets:
 * - GrandBaseObject (sizeof == 0x44): vtable pointer at +0x00, followed by 0x40 bytes of base state (+0x04..+0x43) initialized by the non-inlined base constructor je_render_005a3220(AuroraRendererD3D9*).
 * - MiddleRenderObject : GrandBaseObject (sizeof == 0x6c): adds six 32-bit fields at +0x44, +0x48, +0x4c, +0x50, +0x54, +0x58, a 1-byte boolean flag at +0x5c (with 3 bytes of natural alignment padding at +0x5d..+0x5f), and three 32-bit fields at +0x60, +0x64, +0x68, all zero-initialized.
 * - DerivedRenderObjectD3D9 : MiddleRenderObject (sizeof == 0x6c): adds no extra data members and installs the D3D9 concrete vtable at +0x00.
 * 
 * ABI & Codegen Rationale:
 * - Uses MSVC __thiscall (renderer pointer in ECX, 0 stack arguments, returns object pointer in EAX).
 * - Under /EHsc, operator new (je_crt_006b27aa) creates an SEH frame (fs:0x0) that saves the allocated block at [esp+0xc] and transitions the EH state at [esp+0x18] from 0 to -1 after construction completes, ensuring operator delete runs if GrandBaseObject::GrandBaseObject throws.
 * - Under /O2, both MiddleRenderObject and DerivedRenderObjectD3D9 constructors inline cleanly; MiddleRenderObject's intermediate vtable write is dead-store eliminated, leaving DerivedRenderObjectD3D9's vtable store as the final write after all member zero-initializations, while m_field5c = false in MiddleRenderObject's constructor body executes after the 0x60..0x68 initializer-list stores.
 * 
 * Edge Cases & Modding Notes:
 * - If operator new(0x6c) returns NULL, the null check skips construction (xor esi, esi) but falls straight into the virtual dispatch at vtable offset 0xbc without re-checking the pointer, which would trigger a null-pointer dereference under out-of-memory conditions.
 * - Modders hooking object creation or extending the D3D9 subclass should preserve the 0x6c allocation size (or override the factory cleanly) and account for virtual slot 47 (+0xbc) being called immediately before returning the instance.
 */

#include "je_common.h"

class AuroraRendererD3D9;

class GrandBaseObject {
public:
    GrandBaseObject(AuroraRendererD3D9* renderer);
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void Initialize();

    uint8_t m_baseData[0x40];
};

class MiddleRenderObject : public GrandBaseObject {
public:
    MiddleRenderObject(AuroraRendererD3D9* renderer)
        : GrandBaseObject(renderer)
        , m_field44(0)
        , m_field48(0)
        , m_field4c(0)
        , m_field50(0)
        , m_field54(0)
        , m_field58(0)
        , m_field60(0)
        , m_field64(0)
        , m_field68(0)
    {
        m_field5c = false;
    }

    uint32_t m_field44;
    uint32_t m_field48;
    uint32_t m_field4c;
    uint32_t m_field50;
    uint32_t m_field54;
    uint32_t m_field58;
    bool     m_field5c;
    uint32_t m_field60;
    uint32_t m_field64;
    uint32_t m_field68;
};

class DerivedRenderObjectD3D9 : public MiddleRenderObject {
public:
    DerivedRenderObjectD3D9(AuroraRendererD3D9* renderer)
        : MiddleRenderObject(renderer)
    {
    }

    virtual void VFunc00();
};

class AuroraRendererD3D9 {
public:
    DerivedRenderObjectD3D9* sub_005e3f50();
};

DerivedRenderObjectD3D9* AuroraRendererD3D9::sub_005e3f50() {
    DerivedRenderObjectD3D9* obj = new DerivedRenderObjectD3D9(this);
    obj->Initialize();
    return obj;
}
