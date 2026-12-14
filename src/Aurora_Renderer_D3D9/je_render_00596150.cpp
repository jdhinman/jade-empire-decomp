// Function: je_render_00596150
// Address:  0x00596150 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:38:35.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596150
/*
 * Notes:
 * CRenderDevice::SetActiveShaderByName(const char* szName) is a resource-binding method in the LTI D3D9 renderer (source path .\Lti\RenderDevice.cpp), called during device/rendering state setup (e.g. from 0x00597680).
 * 
 * Struct layout and parameters:
 * - this (ECX): CRenderDevice instance.
 *   - +0x5bc (CDeviceShader* m_pActiveShader): pointer to the currently bound shader/resource object (cleared to NULL when no match is found).
 *   - +0x5e4 (CShaderResourceTable* m_pShaderTable): resource lookup table providing FindByName(const char*) at 0x00593150.
 * - CShaderResourceEntry:
 *   - +0x10 (CDeviceShader* m_pShader): underlying device resource pointer stored in the table entry.
 * - szName ([esp+0x4]): optional resource name string (may be NULL to unbind).
 * 
 * Algorithm and edge cases:
 * If szName is non-null, queries m_pShaderTable->FindByName(szName). If an entry is returned, assigns m_pActiveShader = pEntry->m_pShader and returns immediately. If szName is NULL or the lookup returns NULL, resets m_pActiveShader to NULL.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) checks szName before pushing ESI, branches both null-name and null-lookup paths to a shared mov DWORD PTR [esi+0x5bc], 0 epilogue, and emits a separate inline epilogue (pop esi; ret 4) for the successful assignment path.
 */

#include "je_common.h"

class CDeviceShader;

struct CShaderResourceEntry {
    uint8_t m_pad00[0x10];
    CDeviceShader* m_pShader; // +0x10
};

class CShaderResourceTable {
public:
    CShaderResourceEntry* FindByName(const char* szName);
};

class CRenderDevice {
public:
    uint8_t m_pad00[0x5bc];
    CDeviceShader* m_pActiveShader;      // +0x5bc
    uint8_t m_pad5c0[0x24];
    CShaderResourceTable* m_pShaderTable; // +0x5e4

    void SetActiveShaderByName(const char* szName);
};

void CRenderDevice::SetActiveShaderByName(const char* szName) {
    if (szName != 0) {
        CShaderResourceEntry* pEntry = m_pShaderTable->FindByName(szName);
        if (pEntry != 0) {
            m_pActiveShader = pEntry->m_pShader;
            return;
        }
    }
    m_pActiveShader = 0;
}
