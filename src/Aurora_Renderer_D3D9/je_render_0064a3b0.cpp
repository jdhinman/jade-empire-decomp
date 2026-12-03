// Function: je_render_0064a3b0
// Address:  0x0064a3b0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:25.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a3b0
/*
 * Notes:
 * Purpose: Destructor for the Direct3D 9 renderer subclass in Aurora_Renderer_D3D9.cpp. It invokes the renderer shutdown routine (je_render_00648940), releases a counted reference held at offset +0x2a4, destroys two owned heap-buffer/array members in reverse declaration order (+0x2d4 then +0x2c0 via CRT deallocator je_crt_006b423a), tears down the auxiliary virtual base at +0x29c, and finally invokes the base AuroraRenderer destructor (je_render_005b5840).
 * 
 * Class layout & offsets:
 * - +0x000: PrimaryBase vptr (within AuroraRendererBase)
 * - +0x010: SecondaryBase vptr (within AuroraRendererBase; total base size 0x29c)
 * - +0x29c: AuxInterfaceBase vptr (second direct base class with an inline empty destructor that restores its own vptr at teardown)
 * - +0x2a4: Pointer to a reference-counted object whose int32 reference count resides at [ptr+0x18]
 * - +0x2c0: First owned heap-buffer/array member (data pointer at +0x2c0)
 * - +0x2d4: Second owned heap-buffer/array member (data pointer at +0x2d4)
 * 
 * ABI & MSVC .NET 2003 codegen rationale: Compiled as a __thiscall member destructor (this in ECX, 0 stack args) under /O2 /EHsc. The SEH frame registers fs:0x0 with an 8-byte local stack frame and sets the initial EH unwind state to 3 (covering AuroraRendererBase=0, AuxInterfaceBase=1, m_buf2c0=2, m_buf2d4=3). Because the inlined destructors for +0x2d4 and +0x2c0 call a non-throwing extern "C" deallocator and ~AuxInterfaceBase() only restores [this+0x29c], MSVC elides intermediate EH state writes (2, 1, 0) and transitions directly to -1 before calling je_render_005b5840. Decrementing [eax+0x18] emits `add dword ptr [eax+0x18], 0xffffffff` per MSVC 2003 P4 optimization.
 * 
 * Edge cases for modders: Null checks guard +0x2a4, +0x2d4, and +0x2c0, making teardown safe after partial initialization. Note that +0x2a4 only decrements the refcount and clears the pointer without freeing the pointee, and je_render_00648940 runs while all three derived vtables remain active.
 */

#include "je_common.h"

extern "C" void __cdecl crt_free(void* ptr);

struct RefCountedObj {
    uint8_t pad_00[0x18];
    int32_t m_nRefCount;
};

struct OwnedBuffer {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    ~OwnedBuffer() {
        if (m_pData != 0) {
            crt_free(m_pData);
        }
    }
};

struct PrimaryBase {
    virtual void PrimaryVFunc() = 0;
    uint8_t pad_04[0x0c];
};

struct SecondaryBase {
    virtual void SecondaryVFunc() = 0;
    uint8_t pad_04[0x288];
};

struct AuroraRendererBase : public PrimaryBase, public SecondaryBase {
    ~AuroraRendererBase();
};

struct AuxInterfaceBase {
    virtual void AuxVFunc() {}
    ~AuxInterfaceBase() {}
};

struct sub_0064a3b0 : public AuroraRendererBase, public AuxInterfaceBase {
    uint32_t m_nPad2a0;
    RefCountedObj* m_pRefObj;
    uint8_t pad_2a8[0x18];
    OwnedBuffer m_buf2c0;
    uint8_t pad_2cc[0x08];
    OwnedBuffer m_buf2d4;

    void Shutdown();
    ~sub_0064a3b0();
};

sub_0064a3b0::~sub_0064a3b0() {
    Shutdown();
    if (m_pRefObj != 0) {
        m_pRefObj->m_nRefCount--;
        m_pRefObj = 0;
    }
}
