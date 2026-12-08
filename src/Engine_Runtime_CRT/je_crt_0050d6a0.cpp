// Function: je_crt_0050d6a0
// Address:  0x0050d6a0 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:43:43.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050d6a0
/*
 * Notes:
 * sub_0050d6a0 is a __thiscall routine with three stack args (ret 0xc) that applies an effect source's magnitude to every matching effect already on a creature. It validates the source pointer with a BioWare-style assert: the debug/log object at g+0x8, je_res_006531f0(line 0x258, file, message), returning the failure result global when null. If the target object casts to a creature (vtable slot 6, +0x18), it reads the source's id via je_game_0050f860(0), its type from +0xd8 and a float magnitude via je_game_0050f8f0(0). It then scans the creature's effect list (an Aurora CExoArrayList at creature+0x464: count, allocated, data pointer). Each element access goes through an inlined bounds check that asserts at line 0x72b in the array header. For each effect whose first field (source id) equals the source id, it calls (*GetAt(i))->je_crt_0046da30(type, magnitude, 0) to re-apply or update it. The return value depends on the source's 3-bit kind bitfield (low bits of the word at +0xa): if it equals either of two global kind codes, one global result is returned, otherwise the other. Third arg unused. Modders: this is the refresh path for stacking or duplicate effects from the same source; hooking je_crt_0046da30 sees every per-effect update, and the 0x464 offset locates a creature's active effect list.
 */

#define PAD1(a) virtual void Pad##a();

struct CExoDebug
{
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase
{
    char       m_aData[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGameEffect
{
    int  m_nSourceId;
    void Apply(int nType, float fValue, int nFlags);
};

struct CEffectList
{
    int           m_nCount;
    int           m_nAllocated;
    CGameEffect** m_pData;

    CGameEffect** GetAt(int nIndex);

    __forceinline CGameEffect* operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "exoarraylist.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CNWSCreature
{
    char        m_aData[0x464];
    CEffectList m_Effects;
};

struct CGameObject
{
    PAD1(a0) PAD1(a1) PAD1(a2) PAD1(a3) PAD1(a4) PAD1(a5)
    virtual CNWSCreature* AsNWSCreature();
};

struct CEffectSource
{
    char           m_aData[0xa];
    unsigned short m_nKind : 3;
    unsigned short m_nKindFlags : 13;
    char           m_aData2[0xd8 - 0xc];
    int            m_nType;

    int   GetSourceId(int nIndex);
    float GetValue(int nIndex);
};

extern unsigned short g_nSourceTypeA;
extern unsigned short g_nSourceTypeB;
extern int            g_nApplyResultOther;
extern int            g_nApplyResultMatched;
extern int            g_nApplyResultFailed;

struct CEffectManager
{
    int ApplySourceToObject(CGameObject* pObject, CEffectSource* pSource, int nReserved);
};

int CEffectManager::ApplySourceToObject(CGameObject* pObject, CEffectSource* pSource, int nReserved)
{
    if (pSource == 0) {
        g_pExoBase->m_pDebug->Assert(0x258, "effectmanager.cpp", "pSource != NULL");
        return g_nApplyResultFailed;
    }

    if (pObject != 0 && pObject->AsNWSCreature() != 0) {
        CNWSCreature* pCreature = pObject->AsNWSCreature();
        if (pCreature != 0) {
            int nSourceId = pSource->GetSourceId(0);
            int nType = pSource->m_nType;
            float fValue = pSource->GetValue(0);
            for (int i = 0; i < pCreature->m_Effects.m_nCount; i++) {
                if (pCreature->m_Effects[i]->m_nSourceId == nSourceId) {
                    (*pCreature->m_Effects.GetAt(i))->Apply(nType, fValue, 0);
                }
            }
        }
    }

    if (pSource->m_nKind == g_nSourceTypeA || pSource->m_nKind == g_nSourceTypeB) {
        return g_nApplyResultMatched;
    }
    return g_nApplyResultOther;
}
