// Function: je_game_004130b0
// Address:  0x004130b0 (496 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:04:23.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004130b0
/*
 * Notes:
 * CCameraOcclusion::UpdatePlaceableFades (0x004130b0, 496 B) updates per-frame camera-occlusion alpha fading for all placeables in the active area.
 * 
 * Subsystem & Role:
 * Part of the Aurora camera occlusion subsystem. Called each frame to smoothly fade placeables that currently obstruct the camera's line of sight to the player down to a translucent floor, and smoothly restore unobstructed placeables back to their configured base alpha.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (unused in body; function reads the world manager via `g_pGameApp->m_pWorld` at `g_pGameApp + 0xa0`).
 * - `CNWSArea::m_AreaId` (+0x08): bitfield `CObjectId` whose decoded index selects the active area for object iteration.
 * - `CGameObject::AsPlaceable()` (vtable +0x3c): casts each type-9 area object to `CNWSPlaceable*`.
 * - `CNWSPlaceable::GetModel()` (vtable +0xcc), `CModelInstance::GetNode(0xff)` (vtable +0x0c), `CRenderNode::SetAlpha(float)` (vtable +0x114), `CRenderNode::GetAlpha()` (vtable +0x118).
 * - `CNWSPlaceable::m_bOccluding` (+0x504): nonzero when the placeable is flagged as occluding the camera this frame.
 * - `CNWSPlaceable::m_fBaseAlpha` (+0x59c): target restored alpha when not occluding.
 * 
 * Algorithm & Side Effects:
 * 1. Decodes the current area index from `GetCurrentArea()->m_AreaId` using the extended-bit mask/shift globals, then iterates all type-9 objects via `GetFirstObjectInArea` / `GetNextObjectInArea`.
 * 2. Skips placeables whose root render node `0xff` is null.
 * 3. If `m_bOccluding != 0`, decrements the node's alpha by `0.05f` clamped to a minimum of `0.25f`, calls `SetAlpha` only when the clamped value differs from the original alpha, and marks `bAnyOccluding = 1`.
 * 4. Otherwise, increments the node's alpha by `0.05f` clamped to `m_fBaseAlpha` and calls `SetAlpha` only when changed.
 * 5. Returns `1` if at least one valid placeable was occluding, `0` otherwise.
 * 
 * Compiler Codegen Notes:
 * Assigning `fNewAlpha = GetAlpha(); fOldAlpha = fNewAlpha;` followed by `if (fNewAlpha - 0.05f > 0.25f) fNewAlpha -= 0.05f; else fNewAlpha = 0.25f;` (and the symmetric `+ 0.05f` branch after caching `CNWSPlaceable* pPl = pObj->AsPlaceable()`) matches MSVC 7.1's exact 12-byte stack frame (`sub esp, 0xc`), `fst [esp+0x14]` spill, `fcom`/`fstp`/`fstp st(0)` clamping, and `fucompp` inequality check.
 */

extern unsigned int g_nObjIdExtendedFlag;
extern unsigned int g_nObjIdExtIndexMask;
extern unsigned int g_nObjIdExtIndexShift;
extern unsigned int g_nObjIdStdIndexMask;
extern unsigned int g_nObjIdStdIndexShift;

struct CObjectId {
    unsigned int m_nBits;

    inline unsigned int GetIndex() const {
        if (m_nBits & g_nObjIdExtendedFlag) {
            return (m_nBits & g_nObjIdExtIndexMask) >> g_nObjIdExtIndexShift;
        }
        return (m_nBits & g_nObjIdStdIndexMask) >> g_nObjIdStdIndexShift;
    }
};

struct CNWSArea {
    unsigned char m_pad00[0x08];
    CObjectId m_AreaId;
};

class CRenderNode {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68();
    virtual void SetAlpha(float fAlpha);
    virtual float GetAlpha();
};

class CModelInstance {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CRenderNode* GetNode(int nNodeId);
};

class CNWSPlaceable {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50();
    virtual CModelInstance* GetModel();

    unsigned char m_pad04[0x500];
    int m_bOccluding;
    unsigned char m_pad508[0x94];
    float m_fBaseAlpha;
};

class CGameObject {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14();
    virtual CNWSPlaceable* AsPlaceable();
};

class CWorldManager {
public:
    CNWSArea* GetCurrentArea();
    CGameObject* GetFirstObjectInArea(unsigned int nAreaIdx, int nType, void** ppIter);
    CGameObject* GetNextObjectInArea(unsigned int nAreaIdx, int nType, void** ppIter);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CCameraOcclusion {
public:
    int UpdatePlaceableFades();
};

int CCameraOcclusion::UpdatePlaceableFades() {
    CWorldManager* pWorld = g_pGameApp->m_pWorld;
    unsigned int nAreaIdx = pWorld->GetCurrentArea()->m_AreaId.GetIndex();
    int bAnyOccluding = 0;
    void* pIter;
    CGameObject* pObj = pWorld->GetFirstObjectInArea(nAreaIdx, 9, &pIter);

    while (pObj != 0) {
        if (pObj->AsPlaceable()->GetModel()->GetNode(0xff) != 0) {
            float fNewAlpha;
            float fOldAlpha;
            if (pObj->AsPlaceable()->m_bOccluding != 0) {
                fNewAlpha = pObj->AsPlaceable()->GetModel()->GetNode(0xff)->GetAlpha();
                fOldAlpha = fNewAlpha;
                if (fNewAlpha - 0.05f > 0.25f) {
                    fNewAlpha -= 0.05f;
                } else {
                    fNewAlpha = 0.25f;
                }
                if (fOldAlpha != fNewAlpha) {
                    pObj->AsPlaceable()->GetModel()->GetNode(0xff)->SetAlpha(fNewAlpha);
                }
                bAnyOccluding = 1;
            } else {
                fNewAlpha = pObj->AsPlaceable()->GetModel()->GetNode(0xff)->GetAlpha();
                fOldAlpha = fNewAlpha;
                CNWSPlaceable* pPl = pObj->AsPlaceable();
                if (fNewAlpha + 0.05f < pPl->m_fBaseAlpha) {
                    fNewAlpha += 0.05f;
                } else {
                    fNewAlpha = pObj->AsPlaceable()->m_fBaseAlpha;
                }
                if (fOldAlpha != fNewAlpha) {
                    pObj->AsPlaceable()->GetModel()->GetNode(0xff)->SetAlpha(fNewAlpha);
                }
            }
        }
        pObj = pWorld->GetNextObjectInArea(nAreaIdx, 9, &pIter);
    }

    return bAnyOccluding;
}
