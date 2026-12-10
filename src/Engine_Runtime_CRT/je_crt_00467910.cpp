// Function: je_crt_00467910
// Address:  0x00467910 (353 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:30:19.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467910
/*
 * Notes:
 * FindRoomsIntersectingSegment queries all active rooms in the current area whose model axis-aligned bounding box intersects a given 3D ray/segment, populating and returning a null-terminated global pointer table of up to 64 matching rooms.
 * 
 * Signature & Parameters:
 * - Calling convention: __stdcall (2 stack arguments, ret 0x8).
 * - pStart (esp+0x04), pEnd (esp+0x08): const CVector* pointers defining the query segment endpoints passed directly to AurRayIntersectsBox().
 * 
 * Key Structs & Algorithm:
 * 1. Guards against missing world state: if g_pAppManager->m_pServerInternal or its current CArea (GetCurrentArea()) is null, returns nullptr.
 * 2. Iterates i = 0 .. pArea->m_nRoomCount - 1 while nFound < 64, fetching each 0x1b4-byte CAreaRoom via inline CArea::GetRoom(i) (m_pRooms at CArea+0x1c4, m_nRoomCount at CArea+0x20c).
 * 3. Skips null rooms, rooms with null m_pModel (+0x34), or rooms whose m_nActiveGroup (+0x44) differs from m_nExpectedGroup (+0x30).
 * 4. Fetches model AABB bounds via virtual calls GetMaxBounds() (vtable +0xa8) and GetMinBounds() (vtable +0xa4) into local CVector vMax/vMin, and calls AurRayIntersectsBox(pStart, pEnd, &vMin, &vMax).
 * 5. On hit, appends pRoom to g_apIntersectingRooms[nFound++] (static 65-slot array). After the loop, null-terminates g_apIntersectingRooms[nFound] = nullptr and returns g_apIntersectingRooms.
 * 
 * Codegen Details:
 * Declaring CVector vMin before vMax and caching CAurModel* pModel before testing null reproduces the exact 0x34 stack frame (two 12-byte vectors, two 12-byte sret temporaries, 4-byte nFound), initialization order, and mov ecx,[esi+0x34]; test ecx,ecx under /G7.
 */

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

extern "C" int AurRayIntersectsBox(const CVector* pStart, const CVector* pEnd, const CVector* pMin, const CVector* pMax);

class CAurModel {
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
    virtual void Method5c();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual void Method74();
    virtual void Method78();
    virtual void Method7c();
    virtual void Method80();
    virtual void Method84();
    virtual void Method88();
    virtual void Method8c();
    virtual void Method90();
    virtual void Method94();
    virtual void Method98();
    virtual void Method9c();
    virtual void Methoda0();
    virtual CVector GetMinBounds();
    virtual CVector GetMaxBounds();
};

class CAreaRoom {
public:
    int m_nPad0[12];
    int m_nExpectedGroup;
    CAurModel* m_pModel;
    int m_nPad38[3];
    int m_nActiveGroup;
    int m_nPad48[91];
};

class CArea {
public:
    int m_nPad0[113];
    CAreaRoom* m_pRooms;
    int m_nPad1c8[17];
    int m_nRoomCount;

    CAreaRoom* GetRoom(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nRoomCount) {
            return 0;
        }
        return &m_pRooms[nIndex];
    }
};

class CServerExoAppInternal {
public:
    CArea* GetCurrentArea();
};

class CAppManager {
public:
    int m_nPad0[40];
    CServerExoAppInternal* m_pServerInternal;
};

extern CAppManager* g_pAppManager;
extern CAreaRoom* g_apIntersectingRooms[65];

CAreaRoom** __stdcall FindRoomsIntersectingSegment(const CVector* pStart, const CVector* pEnd) {
    if (g_pAppManager->m_pServerInternal == 0 ||
        g_pAppManager->m_pServerInternal->GetCurrentArea() == 0) {
        return 0;
    }

    CArea* pArea = g_pAppManager->m_pServerInternal->GetCurrentArea();
    CVector vMin;
    CVector vMax;
    int nFound = 0;

    for (int i = 0; i < pArea->m_nRoomCount && nFound < 64; i++) {
        CAreaRoom* pRoom = pArea->GetRoom(i);
        if (pRoom != 0) {
            CAurModel* pModel = pRoom->m_pModel;
            if (pModel != 0 && pRoom->m_nActiveGroup == pRoom->m_nExpectedGroup) {
                vMax = pModel->GetMaxBounds();
                vMin = pRoom->m_pModel->GetMinBounds();
                if (AurRayIntersectsBox(pStart, pEnd, &vMin, &vMax) != 0) {
                    g_apIntersectingRooms[nFound] = pRoom;
                    nFound++;
                }
            }
        }
    }

    g_apIntersectingRooms[nFound] = 0;
    return g_apIntersectingRooms;
}
