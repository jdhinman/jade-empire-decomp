// Function: je_ai_0042b3c0
// Address:  0x0042b3c0 (903 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:28:59.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042b3c0
/*
 * Notes:
 * CAgent::Update (sub_0042b3c0) is the campaign cutscene-camera tick. It is an __thiscall method: this in ECX, five stack arguments (two object pointers, a float, and two flag bytes), callee cleanup ret 0x14. If the unsigned counter at this+0x1EC is zero the call returns immediately.
 * 
 * When the cached animated camera at this+0x204 is null, the first object is asked whether the global animation resource is present. If it is, the camera model is created from that object's name plus the animation resource and three zero flags. A null result logs line 0x1385 from ccampaign.cpp ("CCampaign:CutsceneCameraAnimation could not load animated camera model.") and still falls into the dispatch. If a camera is already cached, the same object is asked to validate the int at this+0x20C. Failure skips the reload. Success clears this+0x21C and, when the walk node at this+0x1E4 exists, decrements the target's count at node-target+0x90 by one (saturating at zero), deactivates the old camera, and loads a replacement. A failed replacement logs line 0x139C with the same message. Either way the new camera is dispatched with the cutscene callback, a "*" name, this, a 10.0f blend, and mode 1.
 * 
 * After that, if the walk node is live and the last flag byte is set, this+0x21C is set and Step() runs. The camera mode is set from the global at the 3-slot, a zero Vector3 is written through the vector setter, and a 4-vector is built from the negated second and third components of the camera vector plus the first component passed by value. That matrix is applied, then the camera hook at this+0x124 is attached to the anim camera under "camerahook" with flags 0 and 3. The "fov" hook index is stored at this+0x208, and the camera's two update slots run.
 * 
 * The second object's name is passed with a stack float (initialized to 0) and the float at this+0x218. That float is then reduced by 0.0003333333 and clamped: below zero becomes 0, and when the first flag byte is set it is instead saturated to FLT_MAX (0x7F7FFFFF). The same flag selects name-mode 2 versus 3, both with 1.0f and -1.0f. If the incoming float argument is greater than zero, the camera hook's fov setter receives it.
 * 
 * The Check2 pointer is written as a conditional whose arms are both &m_nField20C. Both arms are identical, so the compiler keeps a single lea of esi+0x20C and uses EAX, matching the original instruction. No behavior depends on which arm is chosen.
 */

#include "je_common.h"

struct CTargetNode {
    char m_pad00[0x78];
    int m_id;
    char m_pad7C[0x14];
    unsigned m_count;
};

class CAgent;
class CAnimCam;

class CWalkNode {
public:
    virtual void pad000();
    virtual void pad001();
    virtual void pad002();
    virtual void pad003();
    virtual void pad004();
    virtual void pad005();
    virtual void pad006();
    virtual void pad007();
    virtual void pad008();
    virtual void pad009();
    virtual void pad010();
    virtual void pad011();
    virtual void pad012();
    virtual void pad013();
    virtual void pad014();
    virtual void pad015();
    virtual void pad016();
    virtual void pad017();
    virtual void pad018();
    virtual void pad019();
    virtual void pad020();
    virtual void pad021();
    virtual void pad022();
    virtual void pad023();
    virtual void pad024();
    virtual void pad025();
    virtual void pad026();
    virtual void pad027();
    virtual void pad028();
    virtual void pad029();
    virtual void pad030();
    virtual CTargetNode* GetTarget();
};

class CCamHook {
public:
    virtual void pad000();
    virtual void pad001();
    virtual void pad002();
    virtual void pad003();
    virtual void pad004();
    virtual void pad005();
    virtual void pad006();
    virtual void pad007();
    virtual void pad008();
    virtual void pad009();
    virtual void pad010();
    virtual void pad011();
    virtual void pad012();
    virtual void pad013();
    virtual void pad014();
    virtual void pad015();
    virtual void pad016();
    virtual void pad017();
    virtual void pad018();
    virtual void pad019();
    virtual void pad020();
    virtual void SetFov(float f);
    virtual void pad022();
    virtual void pad023();
    virtual void pad024();
    virtual void pad025();
    virtual void pad026();
    virtual void pad027();
    virtual void pad028();
    virtual void pad029();
    virtual void pad030();
    virtual void pad031();
    virtual void pad032();
    virtual void AttachAnim(CAnimCam* cam, char* s, int a, int b);
};

class CObj {
public:
    char* m_pName;
    int Check1(const char* g);
    char* GetName();
    int Check2(void* p);
};

class CErrorSub {
public:
    void Error(int line, const char* file, const char* msg);
};

class CErrorMgr {
public:
    char m_pad0[8];
    CErrorSub* m_pSub8;
};

class CAnimCam {
public:
    virtual void Activate(int n);
    virtual void pad001();
    virtual void pad002();
    virtual void pad003();
    virtual void pad004();
    virtual void pad005();
    virtual void SetName(char* s, float f, int a, char* b, float g, int c);
    virtual void pad007();
    virtual void pad008();
    virtual void SetSomething(char* s, float* p1, float* p2);
    virtual void pad010();
    virtual void pad011();
    virtual void pad012();
    virtual void pad013();
    virtual void pad014();
    virtual void pad015();
    virtual void pad016();
    virtual void pad017();
    virtual void pad018();
    virtual void pad019();
    virtual void pad020();
    virtual void pad021();
    virtual void pad022();
    virtual void pad023();
    virtual void pad024();
    virtual void Dispatch(void (*cb)(int, int, int), char* s, CAgent* self, float f, int n);
    virtual void pad026();
    virtual void pad027();
    virtual void pad028();
    virtual void pad029();
    virtual void pad030();
    virtual void pad031();
    virtual void pad032();
    virtual void AttachCamera(CAnimCam* cam, char* s, int a, int b);
    virtual void pad034();
    virtual void SetMode(float v, int n);
    virtual void pad036();
    virtual void pad037();
    virtual void pad038();
    virtual void SetVector(Vector3* out, Vector3 v);
    virtual void ApplyMatrix2(void* out, Vector4 v);
    virtual void pad041();
    virtual void pad042();
    virtual void pad043();
    virtual Vector4* GetVector(void* out);
    virtual void pad045();
    virtual void pad046();
    virtual void pad047();
    virtual void pad048();
    virtual void pad049();
    virtual void pad050();
    virtual void pad051();
    virtual void pad052();
    virtual void pad053();
    virtual void pad054();
    virtual void pad055();
    virtual void pad056();
    virtual void pad057();
    virtual void pad058();
    virtual void pad059();
    virtual void pad060();
    virtual void pad061();
    virtual void pad062();
    virtual void pad063();
    virtual void pad064();
    virtual void pad065();
    virtual void pad066();
    virtual void pad067();
    virtual void pad068();
    virtual void pad069();
    virtual void pad070();
    virtual void pad071();
    virtual void pad072();
    virtual void pad073();
    virtual void pad074();
    virtual void pad075();
    virtual void pad076();
    virtual void pad077();
    virtual void pad078();
    virtual void pad079();
    virtual void pad080();
    virtual void pad081();
    virtual void pad082();
    virtual void pad083();
    virtual void pad084();
    virtual void pad085();
    virtual void pad086();
    virtual void pad087();
    virtual void pad088();
    virtual void pad089();
    virtual void pad090();
    virtual void pad091();
    virtual void pad092();
    virtual void pad093();
    virtual void pad094();
    virtual void pad095();
    virtual void pad096();
    virtual void pad097();
    virtual int FindHook(char* s);
    virtual void pad099();
    virtual void pad100();
    virtual void pad101();
    virtual void pad102();
    virtual void pad103();
    virtual void pad104();
    virtual void pad105();
    virtual void pad106();
    virtual void pad107();
    virtual void pad108();
    virtual void Update1();
    virtual void pad110();
    virtual void Update2();
};

class CAgent {
public:
    char m_pad000[0x124];
    CCamHook* m_pCamHook;
    char m_pad128[0x1e4 - 0x128];
    CWalkNode* m_pNode;
    int m_nField1E8;
    unsigned m_nField1EC;
    char m_pad1F0[0x204 - 0x1f0];
    CAnimCam* m_pAnimCam;
    int m_nField208;
    int m_nField20C;
    char m_pad210[0x218 - 0x210];
    float m_fField218;
    int m_nField21C;

    void Step();
    void Update(CObj* a3, CObj* a4, float a5, char a6, char a7);
};

extern CErrorMgr* g_pErrorMgr;
extern float g_animData;
extern float g_flt76C908;
extern float g_flt6E3DD4;
extern float g_zero6E1848;

extern "C" void* __cdecl sub_5B61B0(const char* name, const char* path, int a, int b, int c);
extern "C" float __cdecl sub_5C5130(Vector4 v);
extern "C" float __cdecl sub_5C13B0(const Vector4* v);
extern "C" float __cdecl sub_5C1370(const Vector4* v);
extern "C" Vector4* __cdecl sub_5C4CC0(Vector4* out, float a, float b, float c);

extern "C" void __cdecl sub_426630(int, int, int);

void CAgent::Update(CObj* a3, CObj* a4, float a5, char a6, char a7)
{
    Vector4 vOut;
    Vector4 v4;
    Vector4 v3;
    Vector4 v2;
    Vector4 v;

    if (m_nField1EC <= 0)
        return;

    if (m_pAnimCam == 0) {
        if (a3->Check1((const char*)&g_animData)) {
            m_pAnimCam = (CAnimCam*)sub_5B61B0(a3->GetName(), (const char*)&g_animData, 0, 0, 0);
            if (m_pAnimCam == 0)
                g_pErrorMgr->m_pSub8->Error(0x1385, ".\\ccampaign.cpp", "CCampaign:CutsceneCameraAnimation could not load animated camera model.");
            goto L17;
        }
    }
    if (m_pAnimCam == 0)
        goto L18;
    if (!a3->Check2(m_pAnimCam ? &m_nField20C : &m_nField20C))
        goto L18;
    if (m_nField21C != 0) {
        m_nField21C = 0;
        CWalkNode* node = m_pNode;
        if (node != 0) {
            CTargetNode* t = node->GetTarget();
            unsigned n = t->m_count;
            t->m_count = n - (n < 1 ? n : 1);
        }
    }
    if (m_pAnimCam != 0)
        m_pAnimCam->Activate(1);
    m_pAnimCam = (CAnimCam*)sub_5B61B0(a3->GetName(), (const char*)&g_animData, 0, 0, 0);
    if (m_pAnimCam == 0)
        g_pErrorMgr->m_pSub8->Error(0x139c, ".\\ccampaign.cpp", "CCampaign:CutsceneCameraAnimation could not load animated camera model.");
L17:
    m_pAnimCam->Dispatch(sub_426630, "*", this, 10.0f, 1);
L18:
    if (m_pNode != 0 && a7 != 0) {
        m_nField21C = 1;
        Step();
    }

    m_pAnimCam->SetMode(g_flt76C908, 3);

    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    m_pAnimCam->SetVector((Vector3*)&v, *(Vector3*)&v);

    m_pAnimCam->ApplyMatrix2(
        &vOut,
        *sub_5C4CC0(&v4,
            -sub_5C1370(m_pAnimCam->GetVector(&v3)),
            -sub_5C13B0(m_pAnimCam->GetVector(&v2)),
            sub_5C5130(*m_pAnimCam->GetVector(&v))));

    m_pCamHook->AttachAnim(m_pAnimCam, "camerahook", 0, 3);
    m_nField208 = m_pAnimCam->FindHook("fov");
    m_pAnimCam->Update1();
    m_pAnimCam->Update2();

    float local = 0.0f;
    m_pAnimCam->SetSomething(a4->GetName(), &local, &m_fField218);

    m_fField218 = m_fField218 - 0.0003333333f;
    if (m_fField218 < 0.0f)
        m_fField218 = 0.0f;
    else if (a6)
        m_fField218 = 3.4028235e38f;

    if (a6)
        m_pAnimCam->SetName(a4->GetName(), 1.0f, 2, (char*)0, -1.0f, 0);
    else
        m_pAnimCam->SetName(a4->GetName(), 1.0f, 3, (char*)0, -1.0f, 0);

    if (a5 > 0.0f)
        m_pCamHook->SetFov(a5);
}
