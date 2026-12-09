// Function: je_render_005eb8b0
// Address:  0x005eb8b0 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:25:50.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb8b0
/*
 * Notes:
 * Member function CSceneManager::RemoveNode(CSceneNode* pNode) in the scene-graph/renderer subsystem (0x005eb8b0, 204 bytes, __thiscall, 0-byte local frame, dual of 0x005eb7f0).
 * 
 * Role and Algorithm:
 * Detaches a scene node from the spatial renderer and all area render lists.
 * 1. If pNode->m_pSpatialEntry (offset 0x44) is non-null, calls m_pSpatialIndex->UnregisterNode(pNode) (m_pSpatialIndex at offset 0x448, virtual slot 4 / vtable offset 0x10).
 * 2. Scans the two 12-byte CNodeArrayList<CSceneNode*> buckets at offset 0x408 (m_aBuckets[0..1]). On the first bucket containing pNode, removes it via RemoveAt(nIdx) (shifting subsequent elements left and decrementing m_nCount) and breaks out of the loop.
 * 3. Queries pNode->IsTrackedNode() via virtual slot 133 (vtable offset 0x214); if non-zero, removes pNode from m_TrackedNodes at offset 0x3C via m_TrackedNodes.Remove(pNode) (inline Find + RemoveAt).
 * 
 * Compiler Codegen Notes:
 * Taking const T& in Find/Remove and mutating nIndex directly inside RemoveAt's while (nIndex < m_nCount) loop reproduces the exact direct memory comparison cmp eax, DWORD PTR [esi+ecx*4+0x4], lea ecx, [edx-1] count decrement, and esi/edi/ebx callee-saved coloring with zero extra alignment padding.
 */

class CSceneNode {
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003();
    virtual void V004(); virtual void V005(); virtual void V006(); virtual void V007();
    virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011();
    virtual void V012(); virtual void V013(); virtual void V014(); virtual void V015();
    virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023();
    virtual void V024(); virtual void V025(); virtual void V026(); virtual void V027();
    virtual void V028(); virtual void V029(); virtual void V030(); virtual void V031();
    virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035();
    virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043();
    virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047();
    virtual void V048(); virtual void V049(); virtual void V050(); virtual void V051();
    virtual void V052(); virtual void V053(); virtual void V054(); virtual void V055();
    virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063();
    virtual void V064(); virtual void V065(); virtual void V066(); virtual void V067();
    virtual void V068(); virtual void V069(); virtual void V070(); virtual void V071();
    virtual void V072(); virtual void V073(); virtual void V074(); virtual void V075();
    virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083();
    virtual void V084(); virtual void V085(); virtual void V086(); virtual void V087();
    virtual void V088(); virtual void V089(); virtual void V090(); virtual void V091();
    virtual void V092(); virtual void V093(); virtual void V094(); virtual void V095();
    virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131();
    virtual void V132(); virtual int IsTrackedNode();

    unsigned char m_pad04[0x40];
    void* m_pSpatialEntry;
};

class CSpatialIndex {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void UnregisterNode(CSceneNode* pNode);
};

template <typename T>
class CNodeArrayList {
public:
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    int Find(const T& item) {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pData[i] == item) {
                return i;
            }
        }
        return -1;
    }

    void RemoveAt(int nIndex) {
        --m_nCount;
        while (nIndex < m_nCount) {
            m_pData[nIndex] = m_pData[nIndex + 1];
            ++nIndex;
        }
    }

    void Remove(const T& item) {
        RemoveAt(Find(item));
    }
};

class CSceneManager {
public:
    unsigned char m_pad00[0x3c];
    CNodeArrayList<CSceneNode*> m_TrackedNodes;
    unsigned char m_pad48[0x3c0];
    CNodeArrayList<CSceneNode*> m_aBuckets[2];
    unsigned char m_pad420[0x28];
    CSpatialIndex* m_pSpatialIndex;

    void RemoveNode(CSceneNode* pNode);
};

void CSceneManager::RemoveNode(CSceneNode* pNode) {
    if (pNode->m_pSpatialEntry != 0) {
        m_pSpatialIndex->UnregisterNode(pNode);
    }

    for (int i = 0; i < 2; ++i) {
        int nIdx = m_aBuckets[i].Find(pNode);
        if (nIdx != -1) {
            m_aBuckets[i].RemoveAt(nIdx);
            break;
        }
    }

    if (pNode->IsTrackedNode()) {
        m_TrackedNodes.Remove(pNode);
    }
}
