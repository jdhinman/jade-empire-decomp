// Function: je_render_005d7330
// Address:  0x005d7330 (2138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:34:32.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d7330
/*
 * Notes:
 * CAuroraInterface::GetResource (VA 0x005d7330, 2138 bytes, Renderer / Aurora resource bridge) loads a named BioWare Aurora asset by extension into memory and returns a raw data buffer pointer along with byte size (*pOutSize) and Aurora resource type ID (*pOutResType). ABI: static __cdecl member function (plain `ret`, 4 stack arguments: char* pResName at [esp+0x164], char* pExt at [esp+0x160], int* pOutSize at [esp+0x16c], unsigned short* pOutResType at [esp+0x170]; returns void* in EAX; local frame 0x144 bytes with VC7.1 /GS stack cookie for char szExt[256] and C++ EH frame for CExoString temporaries and operator new cleanup). Dispatches uppercased extension strings (stripping an optional leading '.') across 9 resource handlers: MDL (0x7d2, 2002) via CAuroraModel (0x20 bytes, sorted global cache CExoLinkedList g_lstCachedModels searched case-insensitively by CResRef at +0x0c, inserted via AddBefore/AddTail or evicted on LoadModel failure); MDX (0xbc8, 3016) via CAuroraModelX (0x1c bytes); TXI via CExoResMan::Exists(resRef, 0xbc9, 0) preferring embedded TXI metadata from CAuroraProcessedTexture (encoding size as -size - 1 without writing *pOutResType so ReleaseResource recognizes a TXB-backed TXI) and falling back to standalone CAuroraTXI (0x7e6, 2022, 0x20 bytes); MAT (0xbc2, 3010) via CAuroraMAT; MAB (0xbc3, 3011) via CAuroraMAB; TGA (0x3) via CAuroraTexture; VIS (0xbb9, 3001) via CAuroraVisibility; TXB (0xbc9, 3017) via CAuroraProcessedTexture; and PVD (0xb, 11) via BinaryDataResource. Edge cases: returns NULL immediately if any pointer parameter is NULL or pResName is empty, or if allocation or Load* fails (deleting the wrapper via virtual scalar deleting destructor vtable[0]). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: declaring `int bFound = 0;` AFTER initializing `pPos = g_lstCachedModels.GetHeadPos()` and `pModel = g_lstCachedModels.GetHead()` breaks the primary /G6 register-allocator tie in favor of coalescing zero into EDI (bFound and EH state 0 at insn 46) rather than ESI (pModel), eliminating the /G7 fallback peephole mismatches and yielding a 100.00% byte-identical match.
 */

#include <stdio.h>
#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* pStr);
    CExoString AsUpperCase() const;
    int operator==(const CExoString& other) const;
    int operator>(const CExoString& other) const;
};

class CResRef {
public:
    int m_nData[4];

    CResRef(const char* pStr);
    void GetResRefStr(CExoString* pOut) const;
};

class CResHelperBase {
public:
    int m_nAutoRequest;
    void* m_pRes;
    CResRef m_cResRef; // +0x0c..+0x1b (total 0x1c bytes)

    virtual ~CResHelperBase();
    int GetResDataSize();
    void* GetResDataPtr();
};

class CAuroraModel : public CResHelperBase {
public:
    int m_bLoaded; // total 0x20 bytes

    CAuroraModel(const CResRef& resRef, int bAutoRequest);
    int LoadModel();
    int GetModelDataSize();
    void* GetModelDataPtr();
};

class CAuroraModelX : public CResHelperBase {
public:
    CAuroraModelX(CResRef resRef, int bAutoRequest);
    int Load();
    int GetModelDataSize();
    void* GetModelDataPtr();
};

class CAuroraProcessedTexture : public CResHelperBase {
public:
    CAuroraProcessedTexture(CResRef resRef, int bAutoRequest);
    int LoadTexture();
    int GetProcessedTextureTXISize();
    void* GetProcessedTextureTXIPtr();
    int GetProcessedTextureDataSize();
    void* GetProcessedTextureDataPtr();
};

class CAuroraTXI : public CResHelperBase {
public:
    int m_bLoaded; // total 0x20 bytes

    CAuroraTXI(CResRef resRef, int bAutoRequest);
    int LoadTXI();
    int GetTXIDataSize();
    void* GetTXIDataPtr();
};

class CAuroraMAT : public CResHelperBase {
public:
    int m_bLoaded; // total 0x20 bytes

    CAuroraMAT(CResRef resRef, int bAutoRequest);
    int LoadMAT();
    int GetMATDataSize();
    void* GetMATDataPtr();
};

class CAuroraMAB : public CResHelperBase {
public:
    int m_bLoaded; // total 0x20 bytes

    CAuroraMAB(CResRef resRef, int bAutoRequest);
    int LoadMAB();
    int GetMABDataSize();
    void* GetMABDataPtr();
};

class CAuroraTexture : public CResHelperBase {
public:
    int m_bLoaded; // total 0x20 bytes

    CAuroraTexture(CResRef resRef, int bAutoRequest);
    int LoadTexture();
    int GetTextureDataSize();
    void* GetTextureDataPtr();
};

class CAuroraVisibility : public CResHelperBase {
public:
    int m_bLoaded; // total 0x20 bytes

    CAuroraVisibility(CResRef resRef, int bAutoRequest);
    int LoadVisibility();
    int GetVisibilityDataSize();
    void* GetVisibilityDataPtr();
};

class BinaryDataResource : public CResHelperBase {
public:
    int m_bLoaded; // total 0x20 bytes

    BinaryDataResource(const CResRef& resRef);
    int LoadBytes();
    int GetDataSize();
    void* GetDataBytes();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CAuroraModel* m_pObject;
};

class CExoLinkedListAuroraModel {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    unsigned int m_nCount;

    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    CAuroraModel* GetHead() { if (!m_pHead) return 0; return m_pHead->m_pObject; }
    CAuroraModel* GetNext(CExoLinkedListNode** ppPos);
    void Remove(CExoLinkedListNode* pPos);
    void AddBefore(CAuroraModel* pObj, CExoLinkedListNode* pPos);
    void AddTail(CAuroraModel* pObj);
};

class CExoResMan {
public:
    int Exists(const CResRef& resRef, unsigned short nResType, int nTable);
};

extern CExoLinkedListAuroraModel g_lstCachedModels;
extern CExoResMan* g_pExoResMan;
inline CExoResMan* GetExoResMan() { return g_pExoResMan; }

class CAuroraInterface {
public:
    static void* GetResource(char* pResName, char* pExt, int* pOutSize, unsigned short* pOutResType);
};

void* CAuroraInterface::GetResource(char* pResName, char* pExt, int* pOutSize, unsigned short* pOutResType) {
    if (!pExt || !pOutSize || !pResName || pResName[0] == '\0' || !pOutResType) {
        return 0;
    }

    if (*pExt == '.') {
        ++pExt;
    }

    char szExt[256];
    sprintf(szExt, "%s", pExt);
    _strupr(szExt);

    if (strcmp(szExt, "MDL") == 0) {
        CExoString sCurName;
        CExoString sTargetName;
        sTargetName = pResName;
        sTargetName = sTargetName.AsUpperCase();

        CExoLinkedListNode* pPos = g_lstCachedModels.GetHeadPos();
        CAuroraModel* pModel = g_lstCachedModels.GetHead();
        int bFound = 0;
        while (pPos) {
            if (pModel) {
                pModel->m_cResRef.GetResRefStr(&sCurName);
                sCurName = sCurName.AsUpperCase();
                if (sCurName == sTargetName) {
                    bFound = 1;
                    break;
                }
                if (sCurName > sTargetName) {
                    bFound = 0;
                    break;
                }
            }
            pModel = g_lstCachedModels.GetNext(&pPos);
        }

        if (!bFound) {
            pModel = new CAuroraModel(pResName, 0);
            if (!pModel) {
                return 0;
            }
        }

        if (!pModel->LoadModel()) {
            if (bFound) {
                g_lstCachedModels.Remove(pPos);
            }
            if (pModel) {
                delete pModel;
            }
            return 0;
        }

        if (!bFound) {
            if (pPos) {
                g_lstCachedModels.AddBefore(pModel, pPos);
            } else {
                g_lstCachedModels.AddTail(pModel);
            }
        }
        *pOutSize = pModel->GetModelDataSize();
        *pOutResType = 0x7d2;
        return pModel->GetModelDataPtr();
    }
    if (strcmp(szExt, "MDX") == 0) {
        CAuroraModelX* pRes = new CAuroraModelX(pResName, 0);
        if (pRes) {
            if (!pRes->Load()) {
                delete pRes;
                return 0;
            }
            *pOutSize = pRes->GetModelDataSize();
            *pOutResType = 0xbc8;
            return pRes->GetModelDataPtr();
        }
        return 0;
    }
    if (strcmp(szExt, "TXI") == 0) {
        CResRef resRef(pResName);
        if (GetExoResMan()->Exists(resRef, 0xbc9, 0)) {
            CAuroraProcessedTexture* pRes = new CAuroraProcessedTexture(pResName, 0);
            if (pRes) {
                if (!pRes->LoadTexture()) {
                    delete pRes;
                    return 0;
                }
                *pOutSize = -pRes->GetProcessedTextureTXISize() - 1;
                return pRes->GetProcessedTextureTXIPtr();
            }
            return 0;
        } else {
            CAuroraTXI* pRes = new CAuroraTXI(pResName, 0);
            if (pRes) {
                if (!pRes->LoadTXI()) {
                    delete pRes;
                    return 0;
                }
                *pOutSize = pRes->GetTXIDataSize();
                *pOutResType = 0x7e6;
                return pRes->GetTXIDataPtr();
            }
            return 0;
        }
    }
    if (strcmp(szExt, "MAT") == 0) {
        CAuroraMAT* pRes = new CAuroraMAT(pResName, 0);
        if (pRes) {
            if (!pRes->LoadMAT()) {
                delete pRes;
                return 0;
            }
            *pOutSize = pRes->GetMATDataSize();
            *pOutResType = 0xbc2;
            return pRes->GetMATDataPtr();
        }
        return 0;
    }
    if (strcmp(szExt, "MAB") == 0) {
        CAuroraMAB* pRes = new CAuroraMAB(pResName, 0);
        if (pRes) {
            if (!pRes->LoadMAB()) {
                delete pRes;
                return 0;
            }
            *pOutSize = pRes->GetMABDataSize();
            *pOutResType = 0xbc3;
            return pRes->GetMABDataPtr();
        }
        return 0;
    }
    if (strcmp(szExt, "TGA") == 0) {
        CAuroraTexture* pRes = new CAuroraTexture(pResName, 0);
        if (pRes) {
            if (!pRes->LoadTexture()) {
                delete pRes;
                return 0;
            }
            *pOutSize = pRes->GetTextureDataSize();
            *pOutResType = 0x3;
            return pRes->GetTextureDataPtr();
        }
        return 0;
    }
    if (strcmp(szExt, "VIS") == 0) {
        CAuroraVisibility* pRes = new CAuroraVisibility(pResName, 0);
        if (pRes) {
            if (!pRes->LoadVisibility()) {
                delete pRes;
                return 0;
            }
            *pOutSize = pRes->GetVisibilityDataSize();
            *pOutResType = 0xbb9;
            return pRes->GetVisibilityDataPtr();
        }
        return 0;
    }
    if (strcmp(szExt, "TXB") == 0) {
        CAuroraProcessedTexture* pRes = new CAuroraProcessedTexture(pResName, 0);
        if (pRes) {
            if (!pRes->LoadTexture()) {
                delete pRes;
                return 0;
            }
            *pOutSize = pRes->GetProcessedTextureDataSize();
            *pOutResType = 0xbc9;
            return pRes->GetProcessedTextureDataPtr();
        }
        return 0;
    }
    if (strcmp(szExt, "PVD") == 0) {
        BinaryDataResource* pRes = new BinaryDataResource(pResName);
        if (pRes) {
            if (!pRes->LoadBytes()) {
                delete pRes;
                return 0;
            }
            *pOutSize = pRes->GetDataSize();
            *pOutResType = 0xb;
            return pRes->GetDataBytes();
        }
        return 0;
    }

    return 0;
}
