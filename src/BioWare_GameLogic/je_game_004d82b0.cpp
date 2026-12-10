// Function: je_game_004d82b0
// Address:  0x004d82b0 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:27:16.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d82b0
/*
 * Notes:
 * CGameObject::UpdateRoomVisibility updates the object's cached room-visibility state (m_nRoomIndex at +0x38) based on its current area, transform movement since the last frame, room occlusion flags, and a cutscene tag override.
 * 
 * Signature & Parameters:
 * - this (ECX): CGameObject* with virtual slots IsVisibleInArea() (+0x5c) and GetTransform() (+0x74, returning STransform* containing m_vPos at +0x04 and m_vPrevPos at +0x1c), CExoString m_sTag (+0x20), and int m_nRoomIndex (+0x38).
 * 
 * Room Index Encoding & Algorithm:
 * - Non-negative values (>= 0) represent a visible room index; values <= -3 encode an occluded/hidden room via the involution (-3 - nRoom); -1 denotes uninitialized; -2 denotes outside any room.
 * 1. If IsVisibleInArea() is zero, or g_pAppManager->m_pServerInternal or its current CArea is null, resets m_nRoomIndex = 0.
 * 2. Otherwise, compares current vs previous transform positions via AurVectorsEqual(). If unchanged and m_nRoomIndex is neither -1 nor -2, decodes nRoom (inverting <= -3 via -3 - nRoom); for nRoom >= 0, queries CArea::GetRoom(nRoom) and re-encodes m_nRoomIndex as (-3 - nRoom) if the room is non-null and neither IsVisible() nor IsForcedVisible(), else stores nRoom.
 * 3. If the object moved (or m_nRoomIndex was -1/-2), queries FindRoomAtPosition(&m_vPos); if >= 0, encodes hidden rooms via (-3 - m_nRoomIndex), else stores -2.
 * 4. Unconditionally resets m_nRoomIndex = 0 when m_sTag == "j00p_cutscene".
 * 
 * Codegen Details:
 * Evaluating both GetTransform() pointers before AurVectorsEqual and routing FindRoomAtPosition through an inline CServerExoAppInternal::FindRoomInCurrentArea wrapper aligns MSVC 7.1's scratch register round-robin phase (ecx -> edx -> eax) across L68-L95 for a 100% match.
 */

struct CVector {
    float x, y, z;
};

struct STransform {
    int m_nPad0;
    CVector m_vPos;
    int m_nPad10[3];
    CVector m_vPrevPos;
};

extern "C" int AurVectorsEqual(const CVector* pA, const CVector* pB);

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    int operator==(const char* szOther) const;
};

class CAreaRoom {
public:
    int IsVisible();
    int IsForcedVisible();
};

class CArea {
public:
    CAreaRoom* GetRoom(int nRoomIndex);
    int FindRoomAtPosition(const CVector* pPos);
};

class CServerExoAppInternal {
public:
    CArea* GetCurrentArea();
    int FindRoomInCurrentArea(const CVector* pPos) {
        return GetCurrentArea()->FindRoomAtPosition(pPos);
    }
};

class CAppManager {
public:
    int m_nPad0[40];
    CServerExoAppInternal* m_pServerInternal;
};

extern CAppManager* g_pAppManager;

class CGameObject {
public:
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void Method40();
    virtual void Method44();
    virtual void Method48();
    virtual void Method4c();
    virtual void Method50();
    virtual void Method54();
    virtual void Method58();
    virtual int IsVisibleInArea();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual STransform* GetTransform();

    int m_nPad4[7];
    CExoString m_sTag;
    int m_nPad2c[3];
    int m_nRoomIndex;

    void UpdateRoomVisibility();
};

void CGameObject::UpdateRoomVisibility() {
    if (IsVisibleInArea() != 0 &&
        g_pAppManager->m_pServerInternal != 0 &&
        g_pAppManager->m_pServerInternal->GetCurrentArea() != 0) {
        STransform* pTPrev = GetTransform();
        STransform* pTCur = GetTransform();
        if (AurVectorsEqual(&pTCur->m_vPos, &pTPrev->m_vPrevPos) != 0 &&
            m_nRoomIndex != -1 &&
            m_nRoomIndex != -2) {
            int nRoom = m_nRoomIndex;
            if (nRoom <= -3) {
                nRoom = -3 - nRoom;
            }
            if (nRoom >= 0) {
                CAreaRoom* pRoom = g_pAppManager->m_pServerInternal->GetCurrentArea()->GetRoom(nRoom);
                if (pRoom != 0 && pRoom->IsVisible() == 0 && pRoom->IsForcedVisible() == 0) {
                    m_nRoomIndex = -3 - nRoom;
                } else {
                    m_nRoomIndex = nRoom;
                }
            }
        } else {
            m_nRoomIndex = g_pAppManager->m_pServerInternal->FindRoomInCurrentArea(&GetTransform()->m_vPos);
            if (m_nRoomIndex >= 0) {
                CAreaRoom* pRoom = g_pAppManager->m_pServerInternal->GetCurrentArea()->GetRoom(m_nRoomIndex);
                if (pRoom->IsVisible() == 0 && pRoom->IsForcedVisible() == 0) {
                    m_nRoomIndex = -3 - m_nRoomIndex;
                }
            } else {
                m_nRoomIndex = -2;
            }
        }
    } else {
        m_nRoomIndex = 0;
    }

    if (m_sTag == "j00p_cutscene") {
        m_nRoomIndex = 0;
    }
}
