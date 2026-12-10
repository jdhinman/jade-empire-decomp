// Function: je_render_00603470
// Address:  0x00603470 (347 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:16:05.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00603470
/*
 * Notes:
 * FindModelAnimation (0x00603470, 347 B, Aurora_Renderer_D3D9.cpp) resolves a named animation on an Aurora 3D model hierarchy by checking the model's own animation table, any attached sub-models, its inherited supermodel, and finally falling back to the model's "default" animation.
 * 
 * Parameters and key struct layouts:
 * - pModel (SModelInstance*): root model instance containing SModelHeader* m_pHeader (+0x44), SSubModelEntry* m_pSubModels (+0x50, 8-byte entries with SModelInstance* m_pSubModel at +0x00), and int m_nSubModelCount (+0x54).
 * - szAnimName (const char*): case-insensitive animation name to locate; returns null if szAnimName is null.
 * - ppOutOwnerModel (SModelInstance**): optional output pointer initialized to null and populated with the owning sub-model pointer when a match is found inside m_pSubModels.
 * - SModelHeader: SModelAnimation** m_apAnimations (+0x58), int m_nAnimationCount (+0x5C), and SModelInstance* m_pSuperModel (+0x64). Each SModelAnimation stores its name string at +0x08.
 * 
 * Algorithm & side effects:
 * 1. Clears *ppOutOwnerModel = 0 if non-null, and exits returning null when szAnimName is null.
 * 2. Scans pModel->m_pHeader->m_apAnimations[0..count-1] with _stricmp; returns the first matching animation.
 * 3. Scans m_pSubModels[0..m_nSubModelCount-1], calling FindAnimationRecursive(subModel, szAnimName, 0); on hit, records subModel in *ppOutOwnerModel (if non-null) and returns the animation.
 * 4. If m_pHeader->m_pSuperModel is non-null, calls FindAnimationRecursive(m_pSuperModel, szAnimName, 1) and returns any non-null match.
 * 5. Otherwise initializes stack buffer char szDefault[8] = "default" and scans m_pHeader->m_apAnimations for a case-insensitive match against szDefault, returning null if absent.
 * 
 * Compiler codegen details:
 * - Declaring local char szDefault[8] = "default" triggers MSVC 7.1 /GS stack security cookie instrumentation (sub esp, 0xC with __security_check_cookie on every return path) and inline two-dword copy from "default", matching all 132/132 instructions identically.
 */

extern "C" int _stricmp(const char* s1, const char* s2);

struct SModelAnimation {
    uint32_t m_pad00[2];
    char m_szName[32]; // +0x08
};

struct SModelHeader {
    uint32_t m_pad00[0x58 / 4];
    SModelAnimation** m_apAnimations; // +0x58
    int m_nAnimationCount;            // +0x5C
    uint32_t m_pad60;
    struct SModelInstance* m_pSuperModel; // +0x64
};

struct SSubModelEntry {
    struct SModelInstance* m_pSubModel; // +0x00
    uint32_t m_nFlags;                  // +0x04
};

struct SModelInstance {
    uint32_t m_pad00[0x44 / 4];
    SModelHeader* m_pHeader;     // +0x44
    uint32_t m_pad48[2];
    SSubModelEntry* m_pSubModels; // +0x50
    int m_nSubModelCount;         // +0x54
};

extern "C" SModelAnimation* FindAnimationRecursive(SModelInstance* pModel, const char* szAnimName, int bAllowFallback);

extern "C" SModelAnimation* FindModelAnimation(SModelInstance* pModel, const char* szAnimName, SModelInstance** ppOutOwnerModel)
{
    if (ppOutOwnerModel != 0) {
        *ppOutOwnerModel = 0;
    }

    if (szAnimName == 0) {
        return 0;
    }

    int i;
    for (i = 0; i < pModel->m_pHeader->m_nAnimationCount; ++i) {
        if (_stricmp(pModel->m_pHeader->m_apAnimations[i]->m_szName, szAnimName) == 0) {
            return pModel->m_pHeader->m_apAnimations[i];
        }
    }

    for (i = 0; i < pModel->m_nSubModelCount; ++i) {
        SModelAnimation* pFound = FindAnimationRecursive(pModel->m_pSubModels[i].m_pSubModel, szAnimName, 0);
        if (pFound != 0) {
            if (ppOutOwnerModel != 0) {
                *ppOutOwnerModel = pModel->m_pSubModels[i].m_pSubModel;
            }
            return pFound;
        }
    }

    if (pModel->m_pHeader->m_pSuperModel != 0) {
        SModelAnimation* pFound = FindAnimationRecursive(pModel->m_pHeader->m_pSuperModel, szAnimName, 1);
        if (pFound != 0) {
            return pFound;
        }
    }

    char szDefault[8] = "default";
    for (i = 0; i < pModel->m_pHeader->m_nAnimationCount; ++i) {
        if (_stricmp(pModel->m_pHeader->m_apAnimations[i]->m_szName, szDefault) == 0) {
            return pModel->m_pHeader->m_apAnimations[i];
        }
    }

    return 0;
}
