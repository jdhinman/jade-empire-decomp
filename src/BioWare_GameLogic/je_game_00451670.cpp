// Function: je_game_00451670
// Address:  0x00451670 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:44:07.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00451670
/*
 * Notes:
 * Subsystem: Game Camera Rig / Model Hook Query (`CCameraAnchor::GetCameraHookHeight`).
 * 
 * Role:
 * Retrieves the vertical (`Z`) offset of the `"CAMERAHOOK"` attachment node on an entity's primary 3D model (`slot 0xff`). If the model exists and defines a `"CAMERAHOOK"` node, queries its local transform and returns `vPos.z`; if the model lacks the node, falls back to `GetDefaultHeight()` (`0x4503a0`); if no model is present, returns `0.0f`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `EDI`, `CCameraAnchor*`):
 *   - `+0x00`: `CModelContainer* m_pContainer` (vtable `+0x0c` = `GetModel(int)`).
 * - `CModel` returned by `GetModel(0xff)` (saved in `ESI`):
 *   - vtable `+0x188` (slot 98): `int HasNode(const char* szNodeName)`.
 *   - vtable `+0xec` (slot 59): `void GetNodeTransform(const char* szNodeName, Vector3* pPos, CQuaternion* pRot)`.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches `pModel = this->m_pContainer->GetModel(0xff)`.
 * 2. If `pModel != 0`:
 *    - Calls `pModel->HasNode("CAMERAHOOK")`.
 *    - If present, zero-initializes `Vector3 vPos`, initializes `CQuaternion qRot` to `(1.0f, 0.0f, 0.0f, 0.0f)` in descending offset order (`w, z, y, x`), invokes `GetNodeTransform("CAMERAHOOK", &vPos, &qRot)`, and returns `vPos.z` on x87 `ST(0)`.
 *    - Otherwise calls and returns `this->GetDefaultHeight()`.
 * 3. Returns `0.0f` if `pModel == 0`. Pure read-only query.
 * 
 * Edge Cases & Codegen:
 * - Wrapping the body in `if (pModel != 0)` places the `fld 0.0f` epilogue at the tail of the function, matching MSVC 7.1's exact 48-instruction (160-byte) layout.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float x;
    float y;
    float z;
    float w;
};

class CModel {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13(); virtual void Pad14(); virtual void Pad15();
    virtual void Pad16(); virtual void Pad17(); virtual void Pad18(); virtual void Pad19();
    virtual void Pad20(); virtual void Pad21(); virtual void Pad22(); virtual void Pad23();
    virtual void Pad24(); virtual void Pad25(); virtual void Pad26(); virtual void Pad27();
    virtual void Pad28(); virtual void Pad29(); virtual void Pad30(); virtual void Pad31();
    virtual void Pad32(); virtual void Pad33(); virtual void Pad34(); virtual void Pad35();
    virtual void Pad36(); virtual void Pad37(); virtual void Pad38(); virtual void Pad39();
    virtual void Pad40(); virtual void Pad41(); virtual void Pad42(); virtual void Pad43();
    virtual void Pad44(); virtual void Pad45(); virtual void Pad46(); virtual void Pad47();
    virtual void Pad48(); virtual void Pad49(); virtual void Pad50(); virtual void Pad51();
    virtual void Pad52(); virtual void Pad53(); virtual void Pad54(); virtual void Pad55();
    virtual void Pad56(); virtual void Pad57(); virtual void Pad58();
    virtual void GetNodeTransform(const char* szNodeName, Vector3* pPos, CQuaternion* pRot);
    virtual void Pad60(); virtual void Pad61(); virtual void Pad62(); virtual void Pad63();
    virtual void Pad64(); virtual void Pad65(); virtual void Pad66(); virtual void Pad67();
    virtual void Pad68(); virtual void Pad69(); virtual void Pad70(); virtual void Pad71();
    virtual void Pad72(); virtual void Pad73(); virtual void Pad74(); virtual void Pad75();
    virtual void Pad76(); virtual void Pad77(); virtual void Pad78(); virtual void Pad79();
    virtual void Pad80(); virtual void Pad81(); virtual void Pad82(); virtual void Pad83();
    virtual void Pad84(); virtual void Pad85(); virtual void Pad86(); virtual void Pad87();
    virtual void Pad88(); virtual void Pad89(); virtual void Pad90(); virtual void Pad91();
    virtual void Pad92(); virtual void Pad93(); virtual void Pad94(); virtual void Pad95();
    virtual void Pad96(); virtual void Pad97();
    virtual int HasNode(const char* szNodeName);
};

class CModelContainer {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual CModel* GetModel(int nSlot);
};

class CCameraAnchor {
public:
    CModelContainer* m_pContainer;

    float GetDefaultHeight();
    float GetCameraHookHeight();
};

float CCameraAnchor::GetCameraHookHeight() {
    CModel* pModel = this->m_pContainer->GetModel(0xff);
    if (pModel != 0) {
        if (pModel->HasNode("CAMERAHOOK") != 0) {
            Vector3 vPos;
            vPos.x = 0.0f;
            vPos.y = 0.0f;
            vPos.z = 0.0f;
            CQuaternion qRot;
            qRot.w = 0.0f;
            qRot.z = 0.0f;
            qRot.y = 0.0f;
            qRot.x = 1.0f;
            pModel->GetNodeTransform("CAMERAHOOK", &vPos, &qRot);
            return vPos.z;
        }
        return this->GetDefaultHeight();
    }

    return 0.0f;
}
