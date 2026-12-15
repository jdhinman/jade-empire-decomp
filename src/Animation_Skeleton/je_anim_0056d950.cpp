// Function: je_anim_0056d950
// Address:  0x0056d950 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:43:07.904Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056d950
/*
 * Notes:
 * CPanelModelPreview::PlayStatAnimation (__thiscall, this in ECX, 1 stack arg int nStatType, ret 0x4) triggers an attribute-upgrade or greeting animation on the character preview model (CAnimModel* m_pModel at this+0xff0) used during character creation and level-up screens.
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if m_pModel (this+0xff0) is null.
 * 2. Clears/resets active preview loops via three virtual PlayAnimation calls (vtable +0x18, 6 stack args: const char* szAnimName, float fSpeed, int nFlags, int nParam4, float fParam5, int nParam6):
 *    - PlayAnimation(0, 1.0f, 0x1000, 0, -1.0f, 0)
 *    - PlayAnimation("pausef", 1.0f, 0x80, 0, -1.0f, 0)
 *    - PlayAnimation("pausem", 1.0f, 0x80, 0, -1.0f, 0)
 * 3. Checks m_pModel->IsAnimationPlaying() (vtable +0x34); if non-zero, returns without interrupting the current animation.
 * 4. Constructs a 12-byte local CExoString sAnim (0x00653480, SEH state 0) and switches on nStatType via a 4-entry dense jump table (0x0056da94): 0="bodyup", 1="mindup", 2="spiritup", 3="greet" (CExoString::operator= at 0x006537b0).
 * 5. If sAnim.GetLength() (0x006540a0) is non-zero, calls m_pModel->PlayAnimation(sAnim.CStr(), 1.0f, 0x21, 0, -1.0f, 0), then destroys sAnim (0x005a1a50).
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemPoolId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szSource);
    int GetLength();
    const char* CStr();
};

class CAnimModel
{
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void PlayAnimation(const char* szAnimName, float fSpeed, int nFlags, int nParam4, float fParam5, int nParam6);
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual int IsAnimationPlaying();
};

class CPanelModelPreview
{
public:
    unsigned char m_pad00[0xff0];
    CAnimModel* m_pModel;

    void PlayStatAnimation(int nStatType);
};

void CPanelModelPreview::PlayStatAnimation(int nStatType)
{
    if (!m_pModel)
    {
        return;
    }

    m_pModel->PlayAnimation(0, 1.0f, 0x1000, 0, -1.0f, 0);
    m_pModel->PlayAnimation("pausef", 1.0f, 0x80, 0, -1.0f, 0);
    m_pModel->PlayAnimation("pausem", 1.0f, 0x80, 0, -1.0f, 0);

    if (m_pModel->IsAnimationPlaying())
    {
        return;
    }

    CExoString sAnim;
    switch (nStatType)
    {
    case 0:
        sAnim = "bodyup";
        break;
    case 1:
        sAnim = "mindup";
        break;
    case 2:
        sAnim = "spiritup";
        break;
    case 3:
        sAnim = "greet";
        break;
    }

    if (sAnim.GetLength())
    {
        m_pModel->PlayAnimation(sAnim.CStr(), 1.0f, 0x21, 0, -1.0f, 0);
    }
}
