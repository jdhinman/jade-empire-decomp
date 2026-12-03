// Function: je_render_005dcb20
// Address:  0x005dcb20 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:00.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dcb20
/*
 * Notes:
 * Factory routine in Aurora_Renderer_D3D9.cpp that heap-allocates a 0x88-byte concrete D3D9 renderer object via global operator new (je_crt_006b27aa) and returns a pointer to its secondary virtual interface subobject. Object layout: offset 0x00..0x77 (0x78 bytes) is the primary polymorphic base class whose out-of-line constructor is invoked via je_render_005dae70; offset 0x78 (4 bytes) is a secondary pure-virtual interface base whose vftable pointer is written during base construction and then overwritten with the derived secondary vftable; offsets 0x7C, 0x80, and 0x84 are three uint32_t fields on the derived class zero-initialized in the inlined derived constructor (addressed off the derived this pointer in esi). ABI and codegen rationale: __cdecl with 0 arguments. Under MSVC .NET 2003 /EHsc, operator new installs a standard fs:0x0 SEH frame (state 0 around the throwing primary base constructor so operator delete frees the 0x88-byte block if je_render_005dae70 throws). Edge cases: if operator new returns NULL, the derived-to-secondary-base pointer adjustment (+0x78) is skipped and the function returns NULL cleanly without invoking any constructor.
 */

#include "je_common.h"

class CAuroraD3D9Base {
public:
    CAuroraD3D9Base();
    virtual void PrimaryMethod();
    uint8_t m_baseData[0x74];
};

class IAuroraD3D9Interface {
public:
    virtual void InterfaceMethod() = 0;
};

class CAuroraD3D9Object : public CAuroraD3D9Base, public IAuroraD3D9Interface {
public:
    CAuroraD3D9Object()
        : m_field7C(0)
        , m_field80(0)
        , m_field84(0) {}

    virtual void PrimaryMethod();
    virtual void InterfaceMethod();

    uint32_t m_field7C;
    uint32_t m_field80;
    uint32_t m_field84;
};

IAuroraD3D9Interface* __cdecl sub_005dcb20() {
    return new CAuroraD3D9Object();
}
