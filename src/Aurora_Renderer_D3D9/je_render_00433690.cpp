// Function: je_render_00433690
// Address:  0x00433690 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:45:24.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00433690
/*
 * Notes:
 * Role & Subsystem:
 * Render-object registration forwarding method (CAuroraRenderContext::AddRenderObject) in the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Forwards a CObjectId handle and mode flag to an embedded CRenderObjectTable sub-object located at offset +0x58c via RegisterObject (0x46ff70).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CAuroraRenderContext instance.
 *   - Offset +0x58c (m_objectTable): Embedded CRenderObjectTable sub-object.
 * - oidTarget ([esp+0x4]): 4-byte CObjectId passed by value (with an inline copy constructor guarding against self-copy via if (this != &other)).
 * - nMode ([esp+0x8]): Integer registration mode/flag forwarded directly.
 * 
 * Algorithm & Side Effects:
 * Constructs a by-value copy of oidTarget on the outgoing argument stack alongside nMode, adjusts this to &this->m_objectTable (+0x58c), and invokes CRenderObjectTable::RegisterObject (0x46ff70). All table mutations occur inside the callee.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) pushes nMode, reserves a 4-byte slot on the stack (push ecx) for the by-value CObjectId argument, and inlines CObjectId's self-copy guard (mov eax,esp; lea edx,[esp+0xc]; cmp eax,edx; je; mov edx,[esp+0xc]; mov [eax],edx) before add ecx,0x58c / call 0x46ff70 / ret 0x8.
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CRenderObjectTable {
public:
    void RegisterObject(CObjectId oidTarget, int nMode);
};

class CAuroraRenderContext {
public:
    unsigned char m_pad00[0x58c];
    CRenderObjectTable m_objectTable;

    void AddRenderObject(CObjectId oidTarget, int nMode);
};

void CAuroraRenderContext::AddRenderObject(CObjectId oidTarget, int nMode) {
    m_objectTable.RegisterObject(oidTarget, nMode);
}
