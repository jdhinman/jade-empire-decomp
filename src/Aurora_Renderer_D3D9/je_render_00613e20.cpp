// Function: je_render_00613e20
// Address:  0x00613e20 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:41:00.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613e20
/*
 * Notes:
 * DestroyTextureResource releases all backing memory, unregisters, and deletes a renderer STextureResource object. Relevant STextureResource offsets are m_pSystemData (+0x00), m_pName (+0x08), m_nFlags (+0x18, unsigned short), m_pDevice (+0x1c), and m_pVideoHandle (+0x20).
 * 
 * If pTex is null, the function returns immediately. If pDevice is null, it falls back to pTex->m_pDevice. When m_pSystemData is non-null, it releases the system-memory copy via CRT free() and nulls the field; otherwise it invokes the global callback g_pfnReleaseVideoResource(pTex->m_pVideoHandle, pDevice, pTex->m_nFlags) and clears m_pVideoHandle. Next, it scans the global active-texture CExoArrayList (g_aActiveTextures) counting occurrences of pTex; if present, it calls g_aActiveTextures.Remove(pRef), and if the list becomes empty (m_nCount == 0), resets m_nAllocated and m_pElements to zero, deletes the old backing array, and clears m_nCount. Finally, it deletes pTex->m_pName if non-null and deletes pTex itself. Binding pRef = pTex before the pDevice null check reproduces MSVC 7.1's exact spill to [esp+0xc] at instruction 8 while keeping pTex in esi across the function.
 */

#include <stdlib.h>

struct STextureResource {
    void* m_pSystemData;
    unsigned char m_pad04[0x4];
    char* m_pName;
    unsigned char m_pad0c[0xc];
    unsigned short m_nFlags;
    unsigned short m_pad1a;
    void* m_pDevice;
    void* m_pVideoHandle;
};

class CExoTextureList {
public:
    STextureResource** m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Remove(const STextureResource*& pItem);
};

typedef void (*PFNReleaseVideoResource)(void* pHandle, void* pDevice, unsigned short nFlags);

extern PFNReleaseVideoResource g_pfnReleaseVideoResource;
extern CExoTextureList g_aActiveTextures;

void DestroyTextureResource(STextureResource* pTex, void* pDevice) {
    if (!pTex) {
        return;
    }

    const STextureResource* pRef = pTex;
    if (!pDevice) {
        pDevice = pTex->m_pDevice;
    }

    if (pTex->m_pSystemData) {
        free(pTex->m_pSystemData);
        pTex->m_pSystemData = 0;
    } else {
        g_pfnReleaseVideoResource(pTex->m_pVideoHandle, pDevice, pTex->m_nFlags);
        pTex->m_pVideoHandle = 0;
    }

    int nMatches = 0;
    for (int i = 0; i < g_aActiveTextures.m_nCount; ++i) {
        if (g_aActiveTextures.m_pElements[i] == pTex) {
            nMatches++;
        }
    }

    if (nMatches != 0) {
        g_aActiveTextures.Remove(pRef);
        if (g_aActiveTextures.m_nCount == 0) {
            STextureResource** pOld = g_aActiveTextures.m_pElements;
            g_aActiveTextures.m_nAllocated = 0;
            g_aActiveTextures.m_pElements = 0;
            if (pOld) {
                delete[] pOld;
            }
            g_aActiveTextures.m_nCount = 0;
        }
    }

    if (pTex->m_pName) {
        delete[] pTex->m_pName;
        pTex->m_pName = 0;
    }

    delete pTex;
}
