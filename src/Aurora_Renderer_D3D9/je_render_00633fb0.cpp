// Function: je_render_00633fb0
// Address:  0x00633fb0 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:05:37.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633fb0
/*
 * Notes:
 * CAuroraParticleEmitter::CreateParticle (Aurora_Renderer_D3D9.cpp, VA 0x00633fb0, 221 bytes, __thiscall, ret 0x8) allocates, initializes, and registers a single particle instance for an active D3D9 particle emitter.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> edi): CAuroraParticleEmitter*, with m_pEmitterData at +0x04 (CAuroraEmitterData*, whose m_bUseChunk flag lives at +0xdc) and m_fChunkScale (float) at +0x54.
 * - pSpawnInfo (arg0, ebx): Spawn context pointer forwarded to the particle constructor and virtual Init().
 * - fUnusedScale (arg1, float): Legacy/unused scale parameter passed by callers (often 1.0f) and ignored here; local fScale defaults to 1.0f.
 * 
 * Algorithm & Side Effects:
 * 1. Checks m_pEmitterData->m_bUseChunk (+0xdc). If non-zero, overrides fScale with m_fChunkScale (+0x54) and heap-allocates a 0x74-byte CAuroraChunkParticle (ctor 0x006305a0) under an SEH frame.
 * 2. Otherwise, checks the global recycled particle pool g_FreeParticleList (elements pointer at 0x007ee110, count at 0x007ee114). If count > 0, pops the last CAuroraParticle* and decrements the count.
 * 3. If the free list is empty, heap-allocates a 0x70-byte CAuroraParticle (ctor 0x0062fe00).
 * 4. If non-null, calls virtual Init(this, pSpawnInfo, fScale) via vtable +0x08, then registers the particle via AddParticle (0x00632960), and returns the particle pointer (or null on allocation failure).
 * 
 * Compiler Codegen Notes:
 * Caching m_pEmitterData in a local pointer aligns MSVC 7.1's scratch register round-robin phase (eax/ecx/edx). Defining CAuroraParticle::CAuroraParticle in the same TU as a non-throwing __declspec(noinline) constructor (matching its presence earlier in Aurora_Renderer_D3D9.cpp) causes MSVC 7.1 to strip EH from new CAuroraParticle after basic-block layout, preserving the exact Chunk -> FreeList/NewBase -> Join block ordering.
 */

struct CAuroraEmitterData {
    unsigned char m_pad00[0xdc];
    unsigned char m_bUseChunk;
};

struct CAuroraParticleEmitter;

struct CAuroraParticle {
    unsigned char m_pad04[0x6c];

    __declspec(noinline) CAuroraParticle(CAuroraParticleEmitter* pEmitter, void* pSpawnInfo) {
        m_pad04[0] = 0;
    }

    virtual void Destruct();
    virtual void Update();
    virtual void Init(CAuroraParticleEmitter* pEmitter, void* pSpawnInfo, float fScale);
};

struct CAuroraChunkParticle : public CAuroraParticle {
    int m_pChunkModel;

    CAuroraChunkParticle(CAuroraParticleEmitter* pEmitter, void* pSpawnInfo);
};

struct CParticleFreeList {
    CAuroraParticle** m_pElements;
    int m_nNumElements;
};

extern CParticleFreeList g_FreeParticleList;

struct CAuroraParticleEmitter {
    unsigned char m_pad00[0x04];
    CAuroraEmitterData* m_pEmitterData;
    unsigned char m_pad08[0x4c];
    float m_fChunkScale;

    void AddParticle(CAuroraParticle* pParticle);
    CAuroraParticle* CreateParticle(void* pSpawnInfo, float fUnusedScale);
};

CAuroraParticle* CAuroraParticleEmitter::CreateParticle(void* pSpawnInfo, float fUnusedScale) {
    CAuroraEmitterData* pData = m_pEmitterData;
    CAuroraParticle* pParticle = 0;
    float fScale = 1.0f;

    if (pData->m_bUseChunk != 0) {
        fScale = m_fChunkScale;
        pParticle = new CAuroraChunkParticle(this, pSpawnInfo);
    } else if (g_FreeParticleList.m_nNumElements > 0) {
        pParticle = g_FreeParticleList.m_pElements[g_FreeParticleList.m_nNumElements - 1];
        g_FreeParticleList.m_nNumElements--;
    } else {
        pParticle = new CAuroraParticle(this, pSpawnInfo);
    }

    if (pParticle != 0) {
        pParticle->Init(this, pSpawnInfo, fScale);
        AddParticle(pParticle);
    }

    return pParticle;
}
