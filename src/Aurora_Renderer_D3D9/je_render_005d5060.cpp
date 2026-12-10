// Function: je_render_005d5060
// Address:  0x005d5060 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:35:28.824Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5060
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Global Render Resource Cache Management (Aurora_Renderer_D3D9.cpp).
 * Role: RemoveRenderResourcesByName(const char* pszName) scans both global renderer resource pointer lists (at 0x79bb5c and 0x79bb68), releasing and removing every resource whose name matches pszName case-insensitively.
 * 
 * Parameters & Key Struct Offsets:
 * - pszName (const char*): case-insensitive target resource name compared via CRT _stricmp (0x6b56cc).
 * - g_aRenderResourceLists[2] (0x79bb5c..0x79bb74, 2 x 12 bytes): array of two CExoArrayList<CAuroraRenderResource*> structures (+0x00 m_pData, +0x04 m_nNum, +0x08 m_nArraySize).
 * - CAuroraRenderResource: vtable slot +0x58 (index 22) implements virtual const char* GetName().
 * 
 * Algorithm & Side Effects:
 * 1. Loops over both global lists (nList = 0, 1).
 * 2. Iterates each list in reverse from m_nNum - 1 down to 0 so element compaction does not skip subsequent indices.
 * 3. For each entry, compares pszName with entry->GetName() via _stricmp; on match, calls ReleaseRenderResource(entry) (0x599690) and removes the slot via inline RemoveAt(i), decrementing m_nNum and shifting trailing pointers down by one.
 * 
 * Edge Cases & Modding Notes:
 * - Safe when multiple entries share the same name or when either list is empty (m_nNum == 0).
 * - Useful entry point for hot-reloading or evicting cached shaders, materials, or textures by resource name at runtime.
 * - Compiler codegen: reusing the parameter nIndex directly in for (; nIndex < m_nNum; nIndex++) inside inline RemoveAt eliminates the redundant m_nNum register load and yields a 100% 46-instruction match with EBP holding -1.
 */

extern "C" int __cdecl _stricmp(const char* a, const char* b);

class CAuroraRenderResource {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0;
    virtual const char* GetName() = 0;
};

struct CResourcePointerList {
    CAuroraRenderResource** m_pData;
    int m_nNum;
    int m_nArraySize;

    void RemoveAt(int nIndex) {
        m_nNum--;
        for (; nIndex < m_nNum; nIndex++) {
            m_pData[nIndex] = m_pData[nIndex + 1];
        }
    }
};

extern CResourcePointerList g_aRenderResourceLists[2];
extern "C" void __cdecl ReleaseRenderResource(CAuroraRenderResource* pRes);

void __cdecl RemoveRenderResourcesByName(const char* pszName) {
    for (int nList = 0; nList < 2; ++nList) {
        for (int i = g_aRenderResourceLists[nList].m_nNum - 1; i >= 0; --i) {
            if (_stricmp(pszName, g_aRenderResourceLists[nList].m_pData[i]->GetName()) == 0) {
                ReleaseRenderResource(g_aRenderResourceLists[nList].m_pData[i]);
                g_aRenderResourceLists[nList].RemoveAt(i);
            }
        }
    }
}
