// Function: je_anim_004ff1e0
// Address:  0x004ff1e0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T18:21:59.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff1e0
/*
 * Notes:
 * Semantics: binds an animation/skin resref pair to an animation object. Arguments are (CResRef anim, CResRef skin, int mode, char dir) passed by value: the caller materialises both 16-byte resrefs on the stack (sub esp,0x10 plus four dword copies each), so the callee sees them at esp+0x04 and esp+0x14 and returns with ret 0x28 (__thiscall). this+0x04 is the applied CResRef member, this+0x40 is a pointer to the resource manager. The copy helper 0x654e70 reads four dwords from ECX and writes them to the pushed destination plus a zero byte at +0x10, so the destination buffers are 17+ bytes; MSVC rounds each to 20, which is what produces the 0x3c frame plus the /GS cookie at esp+0x3c. The assign helper 0x655020 receives the member in ECX and two pointers, copies the source resref into the member and then the member into the caller temp - the engine's swap-style CResRef assignment. Control flow invariants: both failure paths converge on one epilogue (xor eax,eax then cookie check); the success path returns 1 after the optional store; _strlwr mutates the buffers in place and the manager call consumes them as plain char*. Codegen idiom of note: naming the manager member and calling through it emits mov ecx,[esi+0x40]; mov edx,[ecx] before the two argument pushes, matching the target exactly.
 */

#include "je_common.h"

extern "C" char* __cdecl _strlwr(char* s);

// CResRef in the engine is a 16-byte resource name; the exoresman helpers
// copy it out into a caller buffer and null-terminate it.
struct ResRef {
    uint32_t m_words[4];

    void CopyTo(char* dest);                    // 0x654e70, __thiscall, ret 4
    void Assign(void* out, const ResRef* src);  // 0x655020, __thiscall, ret 8
};

struct ResMan {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void Resolve(char* name, char* skin);  // vtable +0x74
};

struct AnimObj {
    uint32_t m_unused0;     // +0x00
    ResRef m_ref;           // +0x04
    uint8_t m_pad[0x2c];    // +0x14 .. +0x3f
    ResMan* m_pMgr;         // +0x40

    int BindAnim(ResRef anim, ResRef skin, int mode, char dir);
};

int AnimObj::BindAnim(ResRef anim, ResRef skin, int mode, char dir)
{
    char name[20];
    char skinName[20];
    ResRef applied;

    if (m_pMgr == 0 || dir != -1)
        return 0;

    anim.CopyTo(name);
    skin.CopyTo(skinName);
    _strlwr(skinName);
    _strlwr(name);
    m_pMgr->Resolve(name, skinName);
    if (mode != 0)
        m_ref.Assign(&applied, &skin);
    return 1;
}
