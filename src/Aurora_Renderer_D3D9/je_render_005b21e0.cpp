// Function: je_render_005b21e0
// Address:  0x005b21e0 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:38:21.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b21e0
/*
 * Notes:
 * CAurD3D9DerivedNode::~CAurD3D9DerivedNode (Aurora_Renderer_D3D9.cpp, VA 0x005b21e0, 34 bytes) is the virtual destructor of a derived Direct3D 9 render node class (vtable at 0x00706d98) that clears three 16-bit index/count fields at offsets +0x3a4, +0x3a2, and +0x3a0 before chaining into its base class destructor.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 scene/mesh node hierarchy (`Aurora_Renderer_D3D9.cpp`). Resets its derived-class 16-bit state counters/indices on destruction and delegates base cleanup to `CAurD3D9BaseNode::~CAurD3D9BaseNode` (`0x005ac810`).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CAurD3D9DerivedNode` instance being destroyed, forwarded unchanged to the base destructor.
 * - `+0x000`: vtable pointer, restored to `0x00706d98` at entry.
 * - `+0x3a0` (`m_nIndexA`), `+0x3a2` (`m_nIndexB`), `+0x3a4` (`m_nIndexC`): three consecutive 16-bit unsigned short fields zeroed in reverse order (+0x3a4, +0x3a2, +0x3a0).
 * 
 * Algorithm & Side Effects:
 * 1. Clears EAX (`xor eax, eax`) and restores the derived vtable pointer at `[ecx]`.
 * 2. Writes `0` (`ax`) to `[ecx+0x3a4]`, `[ecx+0x3a2]`, and `[ecx+0x3a0]`.
 * 3. Tail-calls `CAurD3D9BaseNode::~CAurD3D9BaseNode` (`jmp 0x005ac810`).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Reuses the single `xor eax, eax` across all three 16-bit stores and applies sibling tail-call optimization to the base-class destructor invocation.
 */

class CAurD3D9BaseNode {
public:
    virtual ~CAurD3D9BaseNode();
};

class CAurD3D9DerivedNode : public CAurD3D9BaseNode {
public:
    unsigned char m_pad004[0x39c];
    unsigned short m_nIndexA;
    unsigned short m_nIndexB;
    unsigned short m_nIndexC;

    virtual ~CAurD3D9DerivedNode();
};

CAurD3D9DerivedNode::~CAurD3D9DerivedNode() {
    m_nIndexC = 0;
    m_nIndexB = 0;
    m_nIndexA = 0;
}
