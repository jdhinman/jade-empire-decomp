// Function: je_render_005d7b90
// Address:  0x005d7b90 (653 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:58:37.387Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d7b90
/*
 * Notes:
 * DestroyAuroraResource(char* pData, int nOffset, unsigned short wType) tears down a cached Aurora renderer resource embedded in a resource record buffer, unlinking textures from the global sorted texture list and cancelling/releasing resource objects before virtual deletion.
 * 
 * Parameters & Key Offsets:
 * - `pData` (`char*`): pointer into the resource record payload.
 * - `nOffset` (`int`): signed offset selector; when `nOffset < 0`, locates an auxiliary header at `pData - nOffset + 3` and handles type `0xbc9` (`CResData::ReleaseData()` + `delete`). When `nOffset >= 0`, selects `pData + nOffset + 4` if `wType == 0xbc8` and `pData - 6` otherwise.
 * - `wType` (`unsigned short`): outer record tag (`0xbc8` selects positive-offset header addressing).
 * - `g_TextureList` (`CExoLinkedList`, global sorted linked list of `CResTexture*` where `CResTexture::m_resRef` sits at `+0x0c` and node payload at `+0x08`).
 * 
 * Algorithm & Resource Type Dispatch:
 * 1. Reads a 16-bit resource type tag `wResType` at `pCursor`, advances `pCursor += 2`, and dispatches across 7 cases:
 *    - `0x000b`, `0x0bb9`: directly deletes `CResBase*` via scalar deleting destructor (vtable `+0x0`).
 *    - `0x07d2`: extracts lowercase ResRef string from `CResTexture::m_resRef` into `sTargetName`, walks `g_TextureList` comparing lowercase `sEntryName`: on equality (`==`), removes the node via `CExoLinkedList::Remove` and breaks to `CancelRequest()` + `delete`; if `sEntryName > sTargetName`, returns early without deleting (sorted list early-out).
 *    - `0x07e6`, `0x0bc2`, `0x0bc3`: invokes `CancelRequest()` (`0x641c20`) then deletes the resource object.
 *    - `0x0bc8`: invokes `ReleaseData()` (`0x641430`) then deletes the resource object.
 * 
 * Compiler Codegen Notes:
 * - Compiled without `/G7` (`dec eax` in switch dispatch) with 4 C++ EH unwind states for `sEntryName`, `sTargetName`, and the two `MakeLower()` return temporaries (`sub esp, 0x30`).
 * - Distinct derived types (`CResObject`, `CResMaterial`, `CResShader`) prevent MSVC from pre-ICF-merging cases `0x7e6`, `0xbc2`, and `0xbc3`, and using `return;` in `0xbc2`/`0xbc3` produces exact `mov edx, [esi]; push 0x1; mov ecx, esi` scheduling in the shared tail destructor block.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString MakeLower() const;
    int operator==(const CExoString& other) const;
    int operator>(const CExoString& other) const;
};

struct CResRef {
    char m_resRef[16];
    void GetResRefStr(CExoString* pOut) const;
};

struct CResBase {
    virtual ~CResBase();
};

struct CResObject : CResBase {
    void CancelRequest();
};

struct CResMaterial : CResBase {
    void CancelRequest();
};

struct CResShader : CResBase {
    void CancelRequest();
};

struct CResData : CResBase {
    void ReleaseData();
};

struct CResTexture : CResObject {
    unsigned char m_pad04[0x08];
    CResRef m_resRef;
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CResTexture* m_pData;
};

struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;

    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    CResTexture* GetAtPos(CExoLinkedListNode* pPos) {
        if (!pPos) {
            return 0;
        }
        return pPos->m_pData;
    }
    CResTexture* GetNext(CExoLinkedListNode*& pPos);
    void Remove(CExoLinkedListNode* pPos);
};

extern CExoLinkedList g_TextureList;

void __cdecl DestroyAuroraResource(char* pData, int nOffset, unsigned short wType) {
    if (nOffset >= 0) {
        char* pCursor;
        if (wType != 0xbc8) {
            pCursor = pData - 6;
        } else {
            pCursor = pData + nOffset + 4;
        }

        unsigned short wResType = *(unsigned short*)pCursor;
        pCursor += 2;

        switch (wResType) {
            case 0x000b: {
                CResBase* pBase = *(CResBase**)pCursor;
                delete pBase;
                break;
            }
            case 0x07d2: {
                CExoString sEntryName;
                CExoString sTargetName;
                CExoLinkedListNode* pNode = g_TextureList.GetHeadPos();
                CResTexture* pCur = g_TextureList.GetAtPos(pNode);
                CResTexture* pTex = *(CResTexture**)pCursor;
                pTex->m_resRef.GetResRefStr(&sTargetName);
                sTargetName = sTargetName.MakeLower();
                while (pNode != 0) {
                    if (pCur) {
                        pCur->m_resRef.GetResRefStr(&sEntryName);
                        sEntryName = sEntryName.MakeLower();
                        if (sEntryName == sTargetName) {
                            g_TextureList.Remove(pNode);
                            break;
                        }
                        if (sEntryName > sTargetName) {
                            return;
                        }
                    }
                    pCur = g_TextureList.GetNext(pNode);
                }
                pTex->CancelRequest();
                delete pTex;
                break;
            }
            case 0x07e6: {
                CResObject* pObj = *(CResObject**)pCursor;
                pObj->CancelRequest();
                delete pObj;
                break;
            }
            case 0x0bb9: {
                CResBase* pBase = *(CResBase**)pCursor;
                delete pBase;
                break;
            }
            case 0x0bc2: {
                CResMaterial* pMat = *(CResMaterial**)pCursor;
                pMat->CancelRequest();
                delete pMat;
                return;
            }
            case 0x0bc3: {
                CResShader* pShd = *(CResShader**)pCursor;
                pShd->CancelRequest();
                delete pShd;
                return;
            }
            case 0x0bc8: {
                CResData* pRes = *(CResData**)pCursor;
                pRes->ReleaseData();
                delete pRes;
                break;
            }
        }
    } else {
        char* pEntry = pData - nOffset + 3;
        if (*(unsigned short*)pEntry == 0xbc9) {
            CResData* pRes = *(CResData**)(pEntry + 2);
            pRes->ReleaseData();
            delete pRes;
        }
    }
}
