// Function: je_render_005b2f60
// Address:  0x005b2f60 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:14:21.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2f60
/*
 * Notes:
 * CAurObject::ApplyTextureByFilter(const char* sFilter, CAurTexture* pTexture) collects matching model hierarchy parts from this render object's root part and applies a texture override to each collected part.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CAurObject renderable model instance.
 * - this + 0x6C (m_pRootPart): pointer to the root CAurPart hierarchy node passed to CollectMatchingParts.
 * - sFilter (stack +0x4): filter/name parameter forwarded to CollectMatchingParts.
 * - pTexture (stack +0x8, ret 0x8): texture or property pointer passed to ApplyTextureToPart for each matched part.
 * - Local CExoArrayList<CAurPart*> (12 bytes): T* m_pElements (+0x0), int m_nNum (+0x4), int m_nArraySize (+0x8).
 * 
 * Algorithm & Side Effects:
 * Initializes an empty CExoArrayList<CAurPart*> under C++ EH unwinding, populates it via __cdecl CollectMatchingParts(m_pRootPart, &aParts, sFilter), and checks if aParts.m_nNum > 0. If so, iterates from 0 to m_nNum - 1 calling __cdecl ApplyTextureToPart(aParts.m_pElements[i], pTexture), destroys the array list (freeing m_pElements if non-null), and returns 1. Otherwise frees any buffer and returns 0.
 * 
 * Compiler Codegen:
 * Using if (aParts.m_nNum > 0) { for (...) ... return 1; } return 0; emits the exact jle branch layout, redundant loop guard, and duplicated inline ~CExoArrayList epilogues.
 */

class CAurPart;
class CAurTexture;

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

extern void __cdecl CollectMatchingParts(CAurPart* pRootPart, CExoArrayList<CAurPart*>* pOutParts, const char* sFilter);
extern int __cdecl ApplyTextureToPart(CAurPart* pPart, CAurTexture* pTexture);

class CAurObject {
public:
    unsigned char m_pad00[0x6C];
    CAurPart* m_pRootPart;

    int ApplyTextureByFilter(const char* sFilter, CAurTexture* pTexture);
};

int CAurObject::ApplyTextureByFilter(const char* sFilter, CAurTexture* pTexture) {
    CExoArrayList<CAurPart*> aParts;
    CollectMatchingParts(m_pRootPart, &aParts, sFilter);
    if (aParts.m_nNum > 0) {
        for (int i = 0; i < aParts.m_nNum; ++i) {
            ApplyTextureToPart(aParts.m_pElements[i], pTexture);
        }
        return 1;
    }
    return 0;
}
