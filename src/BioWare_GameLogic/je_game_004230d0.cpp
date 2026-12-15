// Function: je_game_004230d0
// Address:  0x004230d0 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:28:27.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004230d0
/*
 * Notes:
 * Role & Subsystem:
 * CGameEntity::CGameEntity(uint32_t nObjectId, CParentNode* pParent) is a derived game-entity constructor in BioWare_GameLogic.cpp (returning this in EAX, ret 0x8). It constructs its CGameObjectBase subobject, attaches an intrusive CChildLink node to an optional parent container, and initializes entity spatial/state fields.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CGameEntity* (at least 0xa0 bytes), inheriting CGameObjectBase (0x38 bytes, virtual destructor).
 * - nObjectId ([esp+0x30]): Entity/object identifier forwarded to CGameObjectBase(nObjectId) and stored at m_nObjectId (+0x3c).
 * - pParent ([esp+0x34]): Optional CParentNode* whose CExoPtrArray<CChildLink*> at +0x04 tracks child links.
 * - Key fields: m_childLink (+0x38, CChildLink with non-trivial destructor -> EH state 1), m_vPosition (+0x44, CExoVec3), m_nField58 (+0x58, initialized to 1), m_fRadius (+0x60, initialized to 0.3f / 0x3e99999a), m_vBoundsMin (+0x64), m_vBoundsMax (+0x70), m_vVelocity (+0x7c), and zero-initialized state fields at +0x40, +0x50, +0x54, +0x5c, +0x8c..+0x9c.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs CGameObjectBase(nObjectId) (EH state 0), installs CGameEntity vtable, and default-constructs m_childLink (m_pParent = NULL, EH state 1) and the four CExoVec3 members.
 * 2. Calls inlined m_childLink.SetParent(pParent), which removes this from any prior parent's CExoPtrArray via linear search + shift, updates m_pParent, and appends to pParent->m_children (doubling capacity from 8 via Allocate when full).
 * 3. Initializes remaining state fields, sets m_nField58 = 1 and m_fRadius = 0.3f, and assigns m_vPosition = CExoVec3(0.0f, 0.0f, 0.0f).
 * 
 * Compiler Notes:
 * MSVC 7.1 /O2 /EHsc /G7 allocates a 16-byte local frame for saved this and the temporary CExoVec3(0,0,0), interleaving the 3 float copies with the zero/constant field stores when m_vPosition is assigned last.
 */

#include "je_common.h"

struct CExoVec3 {
    float x, y, z;

    CExoVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CExoVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

template <class T>
class CExoPtrArray {
public:
    T* m_pElements;
    int m_nNum;
    int m_nAllocated;

    void Allocate(int nSize);

    __forceinline int IndexOf(T elem) {
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void Remove(T elem) {
        int idx = IndexOf(elem);
        m_nNum--;
        for (int i = idx; i < m_nNum; i++) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }

    void Add(T elem) {
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }
};

class CChildLink;

class CParentNode {
public:
    void* m_vtable;
    CExoPtrArray<CChildLink*> m_children;
};

class CChildLink {
public:
    CParentNode* m_pParent;

    CChildLink() : m_pParent(0) {}
    ~CChildLink();

    __forceinline void SetParent(CParentNode* pParent) {
        if (m_pParent != 0) {
            m_pParent->m_children.Remove(this);
        }
        m_pParent = pParent;
        if (pParent != 0) {
            pParent->m_children.Add(this);
        }
    }
};

class CGameObjectBase {
public:
    unsigned char m_pad04[0x34];

    CGameObjectBase(uint32_t nId);
    virtual ~CGameObjectBase();
};

class CGameEntity : public CGameObjectBase {
public:
    CChildLink m_childLink;
    uint32_t m_nObjectId;
    uint32_t m_nField40;
    CExoVec3 m_vPosition;
    uint32_t m_nField50;
    uint32_t m_nField54;
    uint32_t m_nField58;
    uint32_t m_nField5c;
    float m_fRadius;
    CExoVec3 m_vBoundsMin;
    CExoVec3 m_vBoundsMax;
    CExoVec3 m_vVelocity;
    uint32_t m_nField88;
    uint32_t m_nField8c;
    uint32_t m_nField90;
    uint32_t m_nField94;
    uint32_t m_nField98;
    uint32_t m_nField9c;

    CGameEntity(uint32_t nObjectId, CParentNode* pParent);
};

CGameEntity::CGameEntity(uint32_t nObjectId, CParentNode* pParent)
    : CGameObjectBase(nObjectId)
{
    m_childLink.SetParent(pParent);
    m_nObjectId = nObjectId;
    m_nField40 = 0;
    m_nField50 = 0;
    m_nField54 = 0;
    m_nField58 = 1;
    m_nField5c = 0;
    m_fRadius = 0.3f;
    m_nField94 = 0;
    m_nField98 = 0;
    m_nField9c = 0;
    m_nField8c = 0;
    m_nField90 = 0;
    m_vPosition = CExoVec3(0.0f, 0.0f, 0.0f);
}
