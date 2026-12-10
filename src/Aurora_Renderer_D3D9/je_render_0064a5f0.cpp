// Function: je_render_0064a5f0
// Address:  0x0064a5f0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:09:34.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a5f0
/*
 * Notes:
 * CWeightedEmitter::RebuildWeights resets the accumulated entry weight sum, prepares each entry in the emitter's array via the parent particle system, accumulates their weights, and tail-calls FinalizeWeights.
 * 
 * Parameters: None (implicit this in ECX).
 * 
 * Key fields on CWeightedEmitter: m_pSystem (+0x2A4, CParticleSystem*), m_aEntries (+0x2C0, CAuroraArray<SWeightedEntry*> with m_pElements at +0x2C0 and m_nCount at +0x2C4), m_pParam (+0x2EC), and m_fTotalWeight (+0x2F4). Each SWeightedEntry stores float m_fWeight at +0x18.
 * 
 * Algorithm: Resets m_fTotalWeight to 0.0f. Iterates i from 0 to m_aEntries.m_nCount - 1, calling m_pSystem->PrepareEntry(m_aEntries.m_pElements[i], m_pParam, 0) and then adding m_aEntries.m_pElements[i]->m_fWeight into m_fTotalWeight. After the loop completes, invokes FinalizeWeights().
 * 
 * Compiler codegen details: MSVC 7.1 writes 0.0f to m_fTotalWeight as an integer immediate store of 0x0, reloads m_aEntries.m_pElements after PrepareEntry due to potential memory aliasing, accumulates m_fTotalWeight with x87 fld/fadd/fstp, and lowers FinalizeWeights() to a sibling tail-call jmp.
 */

struct SWeightedEntry {
    int m_nPad0[6];
    float m_fWeight;
};

class CParticleSystem {
public:
    void PrepareEntry(SWeightedEntry* pEntry, void* pParam, int nFlag);
};

template <class T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

class CWeightedEmitter {
public:
    int m_nPad0[169];
    CParticleSystem* m_pSystem;
    int m_nPad2A8[6];
    CAuroraArray<SWeightedEntry*> m_aEntries;
    int m_nPad2CC[8];
    void* m_pParam;
    int m_nPad2F0;
    float m_fTotalWeight;

    void FinalizeWeights();
    void RebuildWeights();
};

void CWeightedEmitter::RebuildWeights() {
    m_fTotalWeight = 0.0f;
    for (int i = 0; i < m_aEntries.m_nCount; ++i) {
        m_pSystem->PrepareEntry(m_aEntries.m_pElements[i], m_pParam, 0);
        m_fTotalWeight += m_aEntries.m_pElements[i]->m_fWeight;
    }
    FinalizeWeights();
}
