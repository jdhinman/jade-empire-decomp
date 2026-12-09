// Function: je_crt_00407770
// Address:  0x00407770 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:38:13.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00407770
/*
 * Notes:
 * Clones and appends a 48-byte (`0x30`) action/event node into the target object's action queue (`CActionQueueManager::EnqueueActionNode`, `Engine_Runtime_CRT.cpp`, `__thiscall`, `ret 0x4`, called by `0x00407ba0` and `0x004c7ac0`), evicting an older entry when the queue reaches its 14-item cap.
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`): `CActionQueueManager` with `FindQueueIndex(CObjectID)` (`0x00406880`) and `EvictOldestNode(CGameObject*, CExoArrayList<CActionNode*>*)` (`0x00407390`).
 * - `pSource`: Template `CActionNode` (48 bytes: `CObjectID m_oidTarget` at `+0x00`, flags byte `m_nFlags1E` at `+0x1e`).
 * 
 * Key globals & structs:
 * - `g_aActionQueues` (`0x0076ac60`): `CExoArrayList<CActionQueueEntry*>` whose `operator[]` asserts `../commoninclude\exobase.h` line `0x72b` (`1835`) on out-of-range access. Each `CActionQueueEntry` holds `CExoArrayList<CActionNode*> m_aNodes` at `+0x08`.
 * - `g_pAppManager` (`0x0076c924`): holds `CGameState*` at `+0xa0` (`GetObjectByIDRef` at `0x00461950`).
 * 
 * Algorithm & side effects:
 * 1. Looks up `nQueueIdx = FindQueueIndex(pSource->m_oidTarget)`. Returns `NULL` if negative.
 * 2. Fetches `pList = &g_aActionQueues[nQueueIdx]->m_aNodes`.
 * 3. When `pList->m_nNum >= 14` and `(pSource->m_nFlags1E & 0x20) == 0`, resolves the game object and calls `EvictOldestNode(pObj, pList)`.
 * 4. Allocates and constructs a 48-byte `CActionNode` (`operator new(0x30)` + `CActionNode::CActionNode()` at `0x00406230`), copies all 12 dwords from `*pSource` (`rep movsd`), clears bit `0x02` of `m_nFlags1E`, appends `pNewNode` to `pList` (`0x004064a0`), and returns `pNewNode`.
 * 
 * Compiler codegen notes:
 * - `CObjectID` defines an empty inline destructor `~CObjectID() {}` and self-checking copy constructor, which reproduces the exact outgoing argument-slot tracking store (`push ecx; ... mov [esp+0x14], esp; ... pop ecx`). Marking `CActionNode() throw()` omits `fs:0x0` EH, and by-value forwarding wrappers for `Add` and `GetObjectByID` keep `pNewNode` non-address-taken in `EBX`.
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    uint32_t m_nID;

    CObjectID() {}
    ~CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
};

struct CActionNode {
    CObjectID m_oidTarget;   // +0x00..+0x03
    uint8_t m_aPad04[0x1a];  // +0x04..+0x1d
    uint8_t m_nFlags1E;      // +0x1e
    uint8_t m_aPad1F[0x11];  // +0x1f..+0x2f (total 0x30 bytes)

    CActionNode() throw();
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void AddRef(const T& rElem);
    void Add(T elem) { AddRef(elem); }
};

struct CActionQueueEntry {
    uint8_t m_aPad00[0x08];
    CExoArrayList<CActionNode*> m_aNodes; // +0x08
};

extern CExoArrayList<CActionQueueEntry*> g_aActionQueues;

struct CGameObject;

struct CGameState {
    CGameObject* GetObjectByIDRef(const CObjectID& oid);
    CGameObject* GetObjectByID(CObjectID oid) { return GetObjectByIDRef(oid); }
};

struct CExoApp {
    uint8_t m_aPad00[0xa0];
    CGameState* m_pGameState; // +0xa0
};

extern CExoApp* g_pAppManager;

struct CActionQueueManager {
    int FindQueueIndex(CObjectID oid);
    void EvictOldestNode(CGameObject* pObj, CExoArrayList<CActionNode*>* pList);

    CActionNode* EnqueueActionNode(const CActionNode* pSource);
};

CActionNode* CActionQueueManager::EnqueueActionNode(const CActionNode* pSource)
{
    int nQueueIdx = FindQueueIndex(pSource->m_oidTarget);
    if (nQueueIdx < 0) {
        return 0;
    }

    CExoArrayList<CActionNode*>* pList = &g_aActionQueues[nQueueIdx]->m_aNodes;
    if (pList->m_nNum >= 14 && !(pSource->m_nFlags1E & 0x20)) {
        EvictOldestNode(
            g_pAppManager->m_pGameState->GetObjectByID(pSource->m_oidTarget),
            pList);
    }

    CActionNode* pNewNode = new CActionNode();
    *pNewNode = *pSource;
    pNewNode->m_nFlags1E &= ~0x02;
    pList->Add(pNewNode);
    return pNewNode;
}
