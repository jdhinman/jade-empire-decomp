// Function: je_crt_004fbb60
// Address:  0x004fbb60 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:18:06.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbb60
/*
 * Notes:
 * CCombatGroup::HasHostilePair checks all unordered pairs (i, j) of creature members in the group and returns 1 if any pair is hostile (or conditionally neutral with combat-capable flagged members), or 0 otherwise.
 * 
 * Parameters: int bCheckNeutral (non-zero flag enabling the neutral-but-flagged hostility check; ret 4).
 * 
 * Key globals and fields: CCombatGroup::m_aMembers (+0x28: CExoArrayList<CObjectId> with num at +0x28 and element at +0x30), g_oidInvalid (0xFFFFFFFF), g_pAppManager->m_pClientExoApp (+0xA0, providing GetCreatureById(CObjectId*)), CNWSCreature::m_cReputation (+0x58C, providing GetRelation(CNWSCreature*, int)), CNWSCreature::HasStatusFlag(int), and virtual IsCombatCapable() at vtable +0x94.
 * 
 * Algorithm: Returns 0 immediately if m_aMembers.num <= 1. Iterates outer index i = 0..num-1, resolving pA via GetMemberId(i) and GetCreatureById; skips null pointers. Iterates inner index j = i+1..num-1, resolving pB similarly. Calls nRel = pA->m_cReputation.GetRelation(pB, 0). If bCheckNeutral && nRel == 0, returns 1 when (pB->HasStatusFlag(8) || pA->HasStatusFlag(8)) && pB->IsCombatCapable() && pA->IsCombatCapable(). Otherwise returns 1 if nRel == 2. Returns 0 if no pair matches.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) inlines GetMemberId and CExoArrayList::operator[] bounds checks (exobase.h line 1835) at both loop levels and uses add edi, 1 / add esi, 1 under /G7.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectId {
    unsigned int m_nId;
};

extern CObjectId g_oidInvalid;

struct CObjectIdArray {
    int num;
    int array_size;
    CObjectId* element;

    CObjectId operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= num) {
            g_pExoBase->m_pDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return element[nIdx];
    }
};

class CNWSCreature;

class CReputation {
public:
    int GetRelation(CNWSCreature* pOther, int nFlags);
};

class CNWSCreature {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual int IsCombatCapable();

    int m_nPad0[354];
    CReputation m_cReputation;

    int HasStatusFlag(int nFlag);
};

class CClientExoApp {
public:
    CNWSCreature* GetCreatureById(CObjectId* pObjId);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CCombatGroup {
public:
    int m_nPad0[10];
    CObjectIdArray m_aMembers;

    CObjectId GetMemberId(int nIdx) {
        CObjectId oid = g_oidInvalid;
        if (m_aMembers.num > nIdx) {
            oid = m_aMembers[nIdx];
        }
        return oid;
    }

    int HasHostilePair(int bCheckNeutral);
};

int CCombatGroup::HasHostilePair(int bCheckNeutral) {
    int bResult = 0;
    if (m_aMembers.num > 1) {
        for (int i = 0; i < m_aMembers.num; ++i) {
            CObjectId oidA = GetMemberId(i);
            CNWSCreature* pA = g_pAppManager->GetClientExoApp()->GetCreatureById(&oidA);
            if (pA) {
                for (int j = i + 1; j < m_aMembers.num; ++j) {
                    CObjectId oidB = GetMemberId(j);
                    CNWSCreature* pB = g_pAppManager->GetClientExoApp()->GetCreatureById(&oidB);
                    if (pB) {
                        int nRel = pA->m_cReputation.GetRelation(pB, 0);
                        if (bCheckNeutral && nRel == 0) {
                            if ((pB->HasStatusFlag(8) || pA->HasStatusFlag(8)) &&
                                pB->IsCombatCapable() &&
                                pA->IsCombatCapable()) {
                                bResult = 1;
                                break;
                            }
                        } else if (nRel == 2) {
                            bResult = 1;
                            break;
                        }
                    }
                }
                if (bResult) {
                    break;
                }
            }
        }
    }
    return bResult;
}
