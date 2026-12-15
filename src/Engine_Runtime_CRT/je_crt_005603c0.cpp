// Function: je_crt_005603c0
// Address:  0x005603c0 (305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:05:55.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005603c0
/*
 * Notes:
 * CMinimapController::UpdateMinimap updates the active minimap/HUD widget from the current area, player room, and active camera transform and clipping bounds.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (CMinimapController*, passed in `ecx` / saved in `ebx`): holds `CMinimapWidget* m_pWidget` at offset `+0x98`.
 * - `g_pApp` (global CClientExoApp*): holds `CWorldManager* m_pWorldManager` at `+0xa0`, providing `GetCurrentArea()` and `GetPlayerObject()`.
 * - `CArea`: holds `CCamera* m_pCamera` at `+0x1c8`, and exposes `FindRoomAt(Vector3*, int, int)`.
 * - `CPlayerObject`: holds `Vector3 m_vPosition` at `+0x44`.
 * - `CMinimapWidget` (size `0x1b4` bytes): stores clip/bounds floats at `+0x60` (`m_fNearOrMin`) and `+0x64` (`m_fFarOrMax`), and `Vector3 m_vPosition` at `+0x68..+0x70`.
 * - `CCamera`: virtual `GetPosition(Vector3*)` at vtable `+0x0c` and `GetClipPlanes(float*, float*)` at vtable `+0x38`.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves `pArea = g_pApp->GetArea()` and `pCamera = pArea ? pArea->GetCamera() : 0`; exits early if either is null.
 * 2. Queries `pArea->FindRoomAt(&pPlayer->m_vPosition, 0, 0)`. If a room is found, lazily allocates a `0x1b4`-byte `CMinimapWidget` (SEH-guarded `operator new` + constructor) into `m_pWidget` if null, then calls `m_pWidget->SetAreaRoom(pRoom)`.
 * 3. If `m_pWidget` is non-null, fetches camera position (`vtable+0x0c`) and updates `m_pWidget->SetPosition(x, y, z)` (single `m_pWidget` load with integer `mov` for `x` and x87 `fld`/`fstp` for `y`/`z`), then fetches clip planes (`vtable+0x38`) into `+0x64` and `+0x60`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a `0x14`-byte local frame overlaying the `new` temp with `fNear` at `[esp+0x10]`, `fFar` at `[esp+0x0c]`, and `vPos` at `[esp+0x14]`.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CMinimapWidget {
public:
    unsigned char m_pad00[0x60];
    float m_fNearOrMin;
    float m_fFarOrMax;
    Vector3 m_vPosition;
    unsigned char m_pad74[0x1b4 - 0x74];

    CMinimapWidget();
    void SetAreaRoom(void* pRoom);

    inline void SetPosition(float x, float y, float z) {
        m_vPosition.x = x;
        m_vPosition.y = y;
        m_vPosition.z = z;
    }
};

class CCamera {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void GetPosition(Vector3* pOut);
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void GetClipPlanes(float* pNear, float* pFar);
};

class CArea {
public:
    unsigned char m_pad00[0x1c8];
    CCamera* m_pCamera;

    void* FindRoomAt(Vector3* pPos, int nArg2, int nArg3);
    inline CCamera* GetCamera() { return m_pCamera; }
};

class CPlayerObject {
public:
    unsigned char m_pad00[0x44];
    Vector3 m_vPosition;
};

class CWorldManager {
public:
    CArea* GetCurrentArea();
    CPlayerObject* GetPlayerObject();
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorldManager;

    inline CArea* GetArea() {
        return m_pWorldManager ? m_pWorldManager->GetCurrentArea() : 0;
    }
};

extern CClientExoApp* g_pApp;

class CMinimapController {
public:
    unsigned char m_pad00[0x98];
    CMinimapWidget* m_pWidget;

    void UpdateMinimap();
};

void CMinimapController::UpdateMinimap() {
    CArea* pArea = g_pApp->GetArea();
    CCamera* pCamera = pArea ? pArea->GetCamera() : 0;
    if (pCamera && pArea) {
        CPlayerObject* pPlayer = g_pApp->m_pWorldManager->GetPlayerObject();
        void* pRoom = pArea->FindRoomAt(&pPlayer->m_vPosition, 0, 0);
        if (pRoom) {
            if (!m_pWidget) {
                m_pWidget = new CMinimapWidget();
            }
            m_pWidget->SetAreaRoom(pRoom);
        }

        if (m_pWidget) {
            Vector3 vPos;
            pCamera->GetPosition(&vPos);
            m_pWidget->SetPosition(vPos.x, vPos.y, vPos.z);

            float fNear, fFar;
            pCamera->GetClipPlanes(&fNear, &fFar);
            m_pWidget->m_fFarOrMax = fFar;
            m_pWidget->m_fNearOrMin = fNear;
        }
    }
}
