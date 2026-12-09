// Function: je_crt_004bdde0
// Address:  0x004bdde0 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:47:30.654Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bdde0
/*
 * Notes:
 * Tests whether a creature can perceive or shares a visibility/perception zone with a target game object identified by CObjectID (Engine_Runtime_CRT.cpp / creature visibility).
 * 
 * Parameters and Struct Layout (CNWSCreature::CanSeeObjectByID, __thiscall, ret 0x4):
 * - cTargetId (CObjectID passed by value, 4 bytes with copy constructor): target object identifier.
 * - CNWSCreature: +0x550 CObjectIDList* m_pZoneList (accessed via inline GetZoneList()), CanSeeCreature(CNWSCreature*) at 0x004bdce0.
 * - CNWSObject: vtable +0x18 AsCreature(), vtable +0x3c IsZoneObject(), +0x4fc CObjectIDList* m_pZoneList (accessed via inline GetZoneList()).
 * - CObjectIDList: +0x00 int m_nNum, GetAt(int) at 0x004fbe70 returning CObjectID via sret.
 * - Global g_pApp (0x0076c924) -> +0xa0 CGameSession* (GetGameObject at 0x00461950).
 * 
 * Algorithm and Side Effects:
 * - Resolves pObj via g_pApp->GetGameSession()->GetGameObject(cTargetId); returns 0 if null.
 * - If pObj->AsCreature() is non-null, delegates directly to CanSeeCreature(pObj->AsCreature()).
 * - Otherwise, if pObj->IsZoneObject() is non-null, performs an O(N*M) nested loop over GetZoneList() and pObj->GetZoneList(), comparing entries via CObjectID::operator== and returning 1 upon the first match.
 * - Returns 0 if no zone IDs match or the object is neither a creature nor a zone object.
 * 
 * Compiler Codegen Notes:
 * - Using inline GetGameSession() and GetZoneList() getters alongside a copy-constructible CObjectID causes MSVC 7.1 (/O2) to emit sret calls to GetAt(j) then GetAt(i), spill this and pObj to [esp+0x10] and [esp+0x8] in the exact 0x10-byte frame, and allocate EDI/EBX/EBP/ESI identically.
 */

struct CObjectID {
    uint32_t m_nID;

    CObjectID() {}
    CObjectID(const CObjectID& r) : m_nID(r.m_nID) {}
    bool operator==(const CObjectID& r) const { return m_nID == r.m_nID; }
};

struct CObjectIDList {
    int m_nNum;

    CObjectID GetAt(int nIndex);
};

struct CNWSCreature;

struct CNWSObject {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual CNWSCreature* AsCreature();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual int IsZoneObject();

    unsigned char m_pad04[0x4f8];
    CObjectIDList* m_pZoneList; // +0x4fc

    CObjectIDList* GetZoneList() { return m_pZoneList; }
};

struct CGameSession {
    CNWSObject* GetGameObject(const CObjectID& rID);
};

struct CGameApplication {
    unsigned char m_pad00[0xa0];
    CGameSession* m_pGameSession; // +0xa0

    CGameSession* GetGameSession() { return m_pGameSession; }
};

extern CGameApplication* g_pApp;

struct CNWSCreature {
    unsigned char m_pad00[0x550];
    CObjectIDList* m_pZoneList; // +0x550

    CObjectIDList* GetZoneList() { return m_pZoneList; }
    int CanSeeCreature(CNWSCreature* pOther);
    int CanSeeObjectByID(CObjectID cTargetId);
};

int CNWSCreature::CanSeeObjectByID(CObjectID cTargetId)
{
    CNWSObject* pObj = g_pApp->GetGameSession()->GetGameObject(cTargetId);
    if (pObj == 0) {
        return 0;
    }
    if (pObj->AsCreature() != 0) {
        return CanSeeCreature(pObj->AsCreature());
    }
    if (pObj->IsZoneObject() != 0) {
        for (int i = 0; i < GetZoneList()->m_nNum; ++i) {
            for (int j = 0; j < pObj->GetZoneList()->m_nNum; ++j) {
                if (GetZoneList()->GetAt(i) == pObj->GetZoneList()->GetAt(j)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
