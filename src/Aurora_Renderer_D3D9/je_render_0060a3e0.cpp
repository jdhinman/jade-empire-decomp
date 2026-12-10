// Function: je_render_0060a3e0
// Address:  0x0060a3e0 (687 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:05:37.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060a3e0
/*
 * Notes:
 * FindMatchingAnimPartAndNode (0x0060a3e0, 687 bytes, Aurora_Renderer_D3D9.cpp) locates the aligned pair of a runtime CAurPart hierarchy node and a CAurAnimNode animation-tree node starting from the model's animation root.
 * 
 * Parameters & Struct Layouts:
 * - __cdecl bool FindMatchingAnimPartAndNode(CAurPart* pPart, CAurAnimNode* pAnimNode, CAurPart** ppOutPart, CAurAnimNode** ppOutAnimNode).
 * - CAurPart: m_pNode (+0x04, CAurNode*), m_ppChildren (+0x2c, CAurPart**), m_nChildCount (+0x30), m_pParent (+0x34).
 * - CAurNode: m_nNodeNum (+0x04, int16_t), m_pModel (+0x08, CAurModel*), m_pParent (+0x0c, CAurNode*), m_ppChildren (+0x2c), m_nChildCount (+0x30).
 * - CAurAnimNode: m_nNodeNum (+0x04, int16_t), m_ppChildren (+0x2c), m_nChildCount (+0x30), m_nControllerCount (+0x44).
 * - CAurModel: m_pRootNode (+0x28, CAurNode*), m_pAnimRoot (+0xac, CAurNode*), with CAurModel::GetAnimModel() (__thiscall).
 * - CAurArray<int32_t>: m_pData (+0x00), m_nCount (+0x04), m_nAllocated (+0x08), growing by doubling (initial capacity 8).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes *ppOutPart = 0 and *ppOutAnimNode = 0; returns false if either pPart or pAnimNode is null.
 * 2. Descends through single-child, controller-free animation wrapper nodes (m_nChildCount == 1 && m_nControllerCount == 0), matching each child's 16-bit m_nNodeNum against pCurPart's children; returns false if no matching part child exists.
 * 3. Calls pPart->m_pNode->m_pModel->GetAnimModel() and reads pTargetNode = pModel->m_pAnimRoot; returns false if null.
 * 4. If pTargetNode equals pModel->m_pRootNode, or matches m_pNode on any ancestor walking pCurPart->m_pParent, outputs (pSavedPart, pCurAnim) and returns true immediately (before constructing the local CAurArray).
 * 5. Otherwise walks upward from pTargetNode via m_pParent until reaching pSavedPart->m_pNode, recording each parent-to-child index in CAurArray<int32_t> aChildIndices. If the walk reaches a null parent without finding pSavedPart->m_pNode, returns false.
 * 6. Walks back down aChildIndices in reverse order (k = m_nCount - 1 down to 0), stepping pDownPart = pDownPart->m_ppChildren[nChildIdx] and searching pCurAnim's children cyclically starting at nChildIdx via (j + nChildIdx) % nAnimChildCount for a matching m_nNodeNum. Returns false if any step fails; otherwise writes *ppOutPart and *ppOutAnimNode and returns true.
 * 
 * Codegen Details:
 * - Single SEH unwind state protects aChildIndices (~CAurArray frees m_pData when non-null).
 * - Initializing m_nCount, m_nAllocated, then m_pData inside CAurArray's constructor body matches exact stack-store order.
 * - Defining CAurArray<T>::Allocate in-TU lets MSVC 7.1 prove &aChildIndices does not escape, keeping m_nCount in ebx across array writes and loop exit.
 * - Hoisting ppPartChildren, ppParentChildren, and ppAnimChildren locals suppresses pointer strength reduction and preserves indexed [base+idx*4] loads, while separating pSavedPart and pDownPart matches ebp/esp+0x14/esp+0x34 allocation across all 228 instructions.
 */

struct CAurNode;

struct CAurModel {
    unsigned char m_pad00[0x28];
    CAurNode* m_pRootNode;   // +0x28
    unsigned char m_pad2C[0x80];
    CAurNode* m_pAnimRoot;   // +0xac

    CAurModel* GetAnimModel();
};

struct CAurNode {
    unsigned char m_pad00[0x04];
    int16_t m_nNodeNum;      // +0x04
    unsigned char m_pad06[0x02];
    CAurModel* m_pModel;     // +0x08
    CAurNode* m_pParent;     // +0x0c
    unsigned char m_pad10[0x1c];
    CAurNode** m_ppChildren; // +0x2c
    int32_t m_nChildCount;   // +0x30
};

struct CAurAnimNode {
    unsigned char m_pad00[0x04];
    int16_t m_nNodeNum;          // +0x04
    unsigned char m_pad06[0x26];
    CAurAnimNode** m_ppChildren; // +0x2c
    int32_t m_nChildCount;       // +0x30
    unsigned char m_pad34[0x10];
    int32_t m_nControllerCount;  // +0x44
};

struct CAurPart {
    unsigned char m_pad00[0x04];
    CAurNode* m_pNode;       // +0x04
    unsigned char m_pad08[0x24];
    CAurPart** m_ppChildren; // +0x2c
    int32_t m_nChildCount;   // +0x30
    CAurPart* m_pParent;     // +0x34
};

template <typename T>
struct CAurArray {
    T* m_pData;          // +0x00
    int32_t m_nCount;    // +0x04
    int32_t m_nAllocated;// +0x08

    CAurArray() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }
    ~CAurArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    __declspec(noinline) void Allocate(int32_t nSize) {
        T* pNew = new T[nSize];
        for (int32_t k = 0; k < m_nCount; k++) pNew[k] = m_pData[k];
        if (m_pData) delete[] m_pData;
        m_pData = pNew;
        m_nAllocated = nSize;
    }

    void Add(T item) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pData[m_nCount] = item;
        m_nCount++;
    }
};

bool __cdecl FindMatchingAnimPartAndNode(CAurPart* pPart, CAurAnimNode* pAnimNode,
                                         CAurPart** ppOutPart, CAurAnimNode** ppOutAnimNode) {
    *ppOutPart = 0;
    *ppOutAnimNode = 0;

    if (!pPart || !pAnimNode) {
        return false;
    }

    CAurPart* pCurPart = pPart;
    CAurAnimNode* pCurAnim = pAnimNode;

    while (pCurAnim->m_nChildCount == 1 && pCurAnim->m_nControllerCount == 0) {
        CAurAnimNode* pChildAnim = pCurAnim->m_ppChildren[0];
        int32_t nChildNodeNum = pChildAnim->m_nNodeNum;
        int32_t nPartChildCount = pCurPart->m_nChildCount;
        CAurPart** ppPartChildren = pCurPart->m_ppChildren;
        int32_t i;
        for (i = 0; i < nPartChildCount; i++) {
            if (ppPartChildren[i]->m_pNode->m_nNodeNum == nChildNodeNum) {
                pCurPart = ppPartChildren[i];
                pCurAnim = pChildAnim;
                break;
            }
        }
        if (i == nPartChildCount) {
            return false;
        }
    }

    CAurPart* pSavedPart = pCurPart;
    CAurModel* pModel = pPart->m_pNode->m_pModel->GetAnimModel();
    CAurNode* pTargetNode = pModel->m_pAnimRoot;
    if (!pTargetNode) {
        return false;
    }

    int32_t bFound = 0;
    if (pTargetNode == pModel->m_pRootNode) {
        bFound = 1;
    } else {
        while (pCurPart) {
            if (pCurPart->m_pNode == pTargetNode) {
                bFound = 1;
                break;
            }
            pCurPart = pCurPart->m_pParent;
        }
    }
    if (bFound) {
        *ppOutPart = pSavedPart;
        *ppOutAnimNode = pCurAnim;
        return true;
    }

    CAurNode* pStopNode = pSavedPart->m_pNode;
    CAurArray<int32_t> aChildIndices;
    CAurNode* pNode = pTargetNode;
    while (pNode->m_pParent) {
        CAurNode* pParent = pNode->m_pParent;
        int32_t nParentChildren = pParent->m_nChildCount;
        CAurNode** ppParentChildren = pParent->m_ppChildren;
        for (int32_t i = 0; i < nParentChildren; i++) {
            if (ppParentChildren[i] == pNode) {
                aChildIndices.Add(i);
                break;
            }
        }
        if (pNode->m_pParent == pStopNode) {
            break;
        }
        pNode = pNode->m_pParent;
    }

    if (!pNode->m_pParent) {
        return false;
    }

    CAurPart* pDownPart = pSavedPart;
    for (int32_t k = aChildIndices.m_nCount - 1; k >= 0; k--) {
        int32_t nChildIdx = aChildIndices.m_pData[k];
        pDownPart = pDownPart->m_ppChildren[nChildIdx];
        int32_t nNodeNum = pDownPart->m_pNode->m_nNodeNum;
        int32_t nAnimChildCount = pCurAnim->m_nChildCount;
        CAurAnimNode** ppAnimChildren = pCurAnim->m_ppChildren;
        int32_t j;
        for (j = 0; j < nAnimChildCount; j++) {
            int32_t nTestIdx = (j + nChildIdx) % nAnimChildCount;
            if (nNodeNum == ppAnimChildren[nTestIdx]->m_nNodeNum) {
                pCurAnim = ppAnimChildren[nTestIdx];
                break;
            }
        }
        if (j == nAnimChildCount) {
            return false;
        }
    }

    *ppOutPart = pDownPart;
    *ppOutAnimNode = pCurAnim;
    return true;
}
