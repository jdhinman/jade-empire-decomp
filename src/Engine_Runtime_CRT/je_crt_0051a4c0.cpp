// Function: je_crt_0051a4c0
// Address:  0x0051a4c0 (1065 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T00:58:00.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a4c0
/*
 * Notes:
 * Per-frame update method for overhead target health/chi bars (OverheadBar::Update, 1,065 B, 315 instructions). Computes the 3D anchor position from m_pTarget->GetPosHolder()->m_vPos plus m_fHeightOffset (or queries the creature model's hook point via GetHookPos, hiding the bar if no model is attached). Projects the 3D position into 640x480 virtual screen coordinates when in front of the camera (positive dot product with camera forward vector), or pushes it offscreen to g_nScreenWidth * 2 when behind the camera, and centers m_pWidget->m_rect above the target. For creatures, updates health/max health and toggles the chi sub-bar and frame texture based on the active player's combat style (StyleEntry::m_nHasChiBar). For placeables, updates health via PlaceableObj::GetHealth(), sets the placeable label, and hides the chi sub-bar.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
};
static inline float VecDot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct HookString {
    char* m_pData;
    uint32_t m_nLen;
    uint32_t m_nCap;
    ~HookString();
    const char* CStr();
};

struct LabelString {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    LabelString(const char* s);
    LabelString(const LabelString&);
    ~LabelString();
};

struct ResRefObj {
    uint32_t m_resRef[4];
    ResRefObj(const char* s);
};

struct WidgetRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct PosHolder {
    uint32_t m_nPad00;
    Vec3 m_vPos;
};

struct HookNode {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0();
    virtual void GetHookPos(const char* name, Vec3* outPos, int32_t flags);
};

struct ModelObj {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual HookNode* GetNode(int32_t id);
};

struct CreatureObj {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual int32_t GetMaxHealth();
    virtual int32_t GetMaxChi();
    uint8_t pad04[0x46c];
    float m_fHealth;
    uint32_t pad474;
    float m_fChi;
};

struct PlaceableObj {
    uint8_t pad00[0x43c];
    int32_t m_nHealth;
    inline int32_t GetHealth() const { return m_nHealth; }
};

struct TargetObj {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual CreatureObj* AsCreature();
    virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual PlaceableObj* AsPlaceable();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70();
    virtual PosHolder* GetPosHolder();
    virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8();
    virtual ModelObj* GetModel();
};

struct CameraObj {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24();
    virtual Vec3 GetPosition();
    virtual void v2c();
    virtual Vec3 Project(Vec3 pos, int32_t flag);
    virtual Vec3 GetForward();
};

struct ActivePlayer {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118();
    virtual int32_t GetStyleIndex();
};

struct WorldObj {
    uint8_t pad00[0x124];
    CameraObj* m_pCamera;
    ActivePlayer* GetActivePlayer();
};

struct StyleEntry {
    uint8_t pad00[0x8c];
    int32_t m_nHasChiBar;
    uint8_t pad90[0xbc - 0x90];
};

struct StyleArray {
    StyleEntry* m_pData;
};

struct StyleTable {
    uint8_t pad00[0x4c];
    StyleArray m_styles;
};

struct RulesObj {
    uint8_t pad00[0x0c];
    StyleTable* m_pStyleTable;
};

struct AppObj {
    uint8_t pad00[0xa0];
    WorldObj* m_pWorld;
    uint8_t padA4[0x08];
    RulesObj* m_pRules;
};

struct QuadObj {
    void SetTexture(const ResRefObj* res, int32_t flags);
    inline void SetTextureName(const char* s) { ResRefObj r(s); SetTexture(&r, 0); }
};

struct FrameObj {
    uint8_t pad00[0x58];
    QuadObj m_quad;
};

struct SubBarObj {
    uint8_t pad00[0x38];
    uint32_t m_nFlags;
    void SetValue(int32_t val, float time = 0.1f);
    void SetMaxValue(int32_t maxVal);
    inline void SetChi(int32_t val) { SetValue(val, 0.1f); }
    inline void SetVisible(bool b) {
        if (b) m_nFlags |= 2;
        else m_nFlags &= ~2;
    }
};

struct HealthBarWidget {
    virtual void v00();
    virtual void SetRect(WidgetRect* rect);
    WidgetRect m_rect;
    uint8_t pad14[0x4c];
    FrameObj* m_pFrame;
    uint8_t pad64[0x304 - 0x64];
    SubBarObj m_subBar;

    void SetValue(int32_t val, float time = 0.1f);
    void SetMaxValue(int32_t maxVal);
    void SetLabel(LabelString label);
    inline void SetHealth(int32_t val) { SetValue(val, 0.1f); }
    inline void SetFrameTex(const char* s) { ResRefObj r(s); m_pFrame->m_quad.SetTexture(&r, 0); }
};

extern AppObj* g_pApp;
extern int32_t g_nScreenWidth;
extern const char g_szTexChi[];
extern const char g_szTexNoChi[];
extern const char g_szPlaceableLabel[];

struct OverheadBar {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void SetVisible(int32_t vis);
    uint8_t pad04[0x20];
    TargetObj* m_pTarget;
    HealthBarWidget* m_pWidget;
    float m_fHeightOffset;

    HookString GetHookName();
    inline void SetFrameTex(const char* s) { ResRefObj r(s); m_pWidget->m_pFrame->m_quad.SetTexture(&r, 0); }
    void sub_0051a4c0(int32_t arg1, int32_t arg2);
};

void OverheadBar::sub_0051a4c0(int32_t arg1, int32_t arg2) {
    Vec3 pos = m_pTarget->GetPosHolder()->m_vPos;
    pos.z += m_fHeightOffset;

    if (m_pTarget->AsCreature() != 0) {
        if (m_pTarget->GetModel() != 0) {
            m_pTarget->GetModel()->GetNode(0xff)->GetHookPos(GetHookName().CStr(), &pos, 0);
        } else {
            SetVisible(0);
        }
    }

    float screenX;
    Vec3 screenPos;
    screenPos.y = 0.0f;
    Vec3 camDir = g_pApp->m_pWorld->m_pCamera->GetForward();
    if (VecDot(pos - g_pApp->m_pWorld->m_pCamera->GetPosition(), camDir) >= 0.0f) {
        screenPos = g_pApp->m_pWorld->m_pCamera->Project(pos, 1);
        screenX = screenPos.x * 640.0f;
        screenPos.y = screenPos.y * 480.0f;
    } else {
        screenX = (float)(g_nScreenWidth * 2);
    }

    WidgetRect rect = m_pWidget->m_rect;
    rect.x = (int32_t)(screenX - (float)(rect.w / 2));
    rect.y = (int32_t)(screenPos.y - (float)rect.h);
    m_pWidget->SetRect(&rect);

    if (m_pTarget->AsCreature() != 0) {
        m_pWidget->SetHealth((int32_t)m_pTarget->AsCreature()->m_fHealth);
        m_pWidget->SetMaxValue(m_pTarget->AsCreature()->GetMaxHealth());

        ActivePlayer* player = g_pApp->m_pWorld->GetActivePlayer();
        StyleArray* styles = &g_pApp->m_pRules->m_pStyleTable->m_styles;
        int32_t idx = player->GetStyleIndex();
        if (styles->m_pData[idx].m_nHasChiBar != 0) {
            m_pWidget->m_subBar.SetVisible(true);
            m_pWidget->m_subBar.SetChi((int32_t)m_pTarget->AsCreature()->m_fChi);
            m_pWidget->m_subBar.SetMaxValue(m_pTarget->AsCreature()->GetMaxChi());
            SetFrameTex(g_szTexChi);
        } else {
            m_pWidget->m_subBar.SetVisible(false);
            SetFrameTex(g_szTexNoChi);
        }
    } else if (m_pTarget->AsPlaceable() != 0) {
        m_pWidget->SetHealth(m_pTarget->AsPlaceable()->GetHealth());
        m_pWidget->SetLabel(LabelString(g_szPlaceableLabel));
        m_pWidget->m_subBar.SetVisible(false);
    }
}
