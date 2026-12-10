// Function: je_crt_0051cea0
// Address:  0x0051cea0 (539 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:27:57.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051cea0
/*
 * Notes:
 * CGuiMouse::Update(SMouseInputState* pInput) polls the Win32 pointer and client-window coordinates, translates mouse position into GUI space, processes button transitions, wheel deltas, and keyboard modifier keys, and dispatches GUI hover hit-testing (Engine_Runtime_CRT / GUI Input subsystem).
 * 
 * Parameters and State:
 * - Takes SMouseInputState* pInput (+0x08 on stack, __thiscall ret 4), containing three 0x1c-byte button entries (+0x00..+0x53), wheel down delta (+0x54), and wheel up delta (+0x70).
 * - Updates CGuiMouse fields: scaled GUI coordinates m_nX/m_nY (+0x00/+0x04), center coordinates m_nCenterX/m_nCenterY (+0x10/+0x14), free-pointer flag m_bFreePointer (+0x20), hover control m_pHoverControl (+0x28), pressed/released/held button masks (+0x2c/+0x30/+0x34), wheel delta (+0x38), and Shift/Ctrl/Alt modifier mask (+0x3c).
 * 
 * Algorithm and Side Effects:
 * - Computes inverse GUI scale factors (1.0f / g_fGuiScaleX, 1.0f / g_fGuiScaleY), calls Win32 GetPointerPos and GetWindowInfo(g_hMainWindow, &wi), saves previous coordinates, computes client-relative g_nMouseX/g_nMouseY, and truncates scaled coordinates to integer m_nX/m_nY.
 * - Recenters the OS pointer via SetPointerPos(m_nCenterX, m_nCenterY) when !m_bFreePointer && g_bLockPointer && !g_pAppManager->m_bWindowed (+0x3c).
 * - Clears m_nReleasedButtons and m_nPressedButtons; if mouse position changed, records 64-bit timestamp g_pExoBase->m_pTimer->GetTime() into g_pAppManager->m_nLastInputTime (+0x50..+0x54) and sets movement bit 0x20 in m_nPressedButtons.
 * - If pInput is non-null, loops over buttons 0..2 switching on state (1=pressed, 2=released, 3=held -> 1 << i), sums wheel deltas (setting bit 0x10 if non-zero), and maps DirectInput key states at g_pAppManager+0xdc (Shift 0x2a/0x36 -> 1, Ctrl 0x1d/0x9d -> 2, Alt 0x38/0xb8 -> 4).
 * - When any button/movement/wheel bit is active in (m_nPressedButtons | m_nReleasedButtons), updates m_pHoverControl from g_pCaptureControl->GetControl() (vtbl +0x0c) if captured, or calls g_pAppManager->m_pGuiManager->HitTest(m_nX, m_nY, &m_pHoverControl).
 * 
 * Compiler Codegen Notes:
 * - Caching CAppManager* pApp = g_pAppManager hoists g_pAppManager into edi across the 64-bit GetTime() call and matches the exact push edi placement and loop alignment.
 * - Using __declspec(dllimport) Win32 declarations emits indirect IAT calls, and unsigned char key state bit-tests with & 0x80 emit test reg8, reg8 + jns.
 */

struct SPoint {
    int x;
    int y;
};

struct SRect {
    int left;
    int top;
    int right;
    int bottom;
};

struct SWindowInfo {
    unsigned int cbSize;
    SRect rcWindow;
    SRect rcClient;
    unsigned int dwStyle;
    unsigned int dwExStyle;
    unsigned int dwWindowStatus;
    unsigned int cxWindowBorders;
    unsigned int cyWindowBorders;
    unsigned short atomWindowType;
    unsigned short wCreatorVersion;
};

extern "C" {
    __declspec(dllimport) int __stdcall GetPointerPos(SPoint* lpPoint);
    __declspec(dllimport) int __stdcall GetWindowInfo(void* hwnd, SWindowInfo* pwi);
    __declspec(dllimport) int __stdcall SetPointerPos(int X, int Y);
}

extern float g_fGuiScaleX;
extern float g_fGuiScaleY;
extern void* g_hMainWindow;
extern int g_nMouseX;
extern int g_nMouseY;
extern int g_nPrevMouseX;
extern int g_nPrevMouseY;
extern int g_bLockPointer;

class CExoTimer {
public:
    __int64 GetTime();
};

class CExoBase {
public:
    int m_nPad00;
    CExoTimer* m_pTimer; // +0x04
};

class CGuiManager {
public:
    void HitTest(int nX, int nY, void** ppOutControl);
};

class CAppManager {
public:
    int m_nPad00[15];
    int m_bWindowed;              // +0x3c
    int m_nPad40[4];
    __int64 m_nLastInputTime;     // +0x50
    int m_nPad58[23];
    CGuiManager* m_pGuiManager;   // +0xb4
    int m_nPadB8[9];
    unsigned char m_aKeyState[256]; // +0xdc

    void SetLastInputTime(__int64 nTime) { m_nLastInputTime = nTime; }
};

class CGuiCapture {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void* GetControl(); // +0x0c
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;
extern CGuiCapture* g_pCaptureControl;

struct SMouseButtonState {
    int m_nState;
    int m_nPad04[6]; // total 0x1c bytes
};

struct SMouseInputState {
    SMouseButtonState m_aButtons[3]; // +0x00..+0x53
    int m_nWheelDown;                // +0x54
    int m_nPad58[6];
    int m_nWheelUp;                  // +0x70
};

class CGuiMouse {
public:
    int m_nX;               // +0x00
    int m_nY;               // +0x04
    int m_nPad08[2];
    int m_nCenterX;         // +0x10
    int m_nCenterY;         // +0x14
    int m_nPad18[2];
    int m_bFreePointer;      // +0x20
    int m_nPad24;
    void* m_pHoverControl;  // +0x28
    int m_nPressedButtons;  // +0x2c
    int m_nReleasedButtons; // +0x30
    int m_nHeldButtons;     // +0x34
    int m_nWheelDelta;      // +0x38
    int m_nModifiers;       // +0x3c

    void Update(SMouseInputState* pInput);
};

void CGuiMouse::Update(SMouseInputState* pInput) {
    float fInvScaleX = 1.0f / g_fGuiScaleX;
    float fInvScaleY = 1.0f / g_fGuiScaleY;

    SPoint pt;
    SWindowInfo wi;
    GetPointerPos(&pt);
    GetWindowInfo(g_hMainWindow, &wi);

    g_nPrevMouseX = g_nMouseX;
    g_nPrevMouseY = g_nMouseY;
    g_nMouseX = pt.x - wi.rcClient.left;
    g_nMouseY = pt.y - wi.rcClient.top;

    m_nX = (int)(g_nMouseX * fInvScaleX);
    m_nY = (int)(g_nMouseY * fInvScaleY);

    if (!m_bFreePointer && g_bLockPointer && !g_pAppManager->m_bWindowed) {
        SetPointerPos(m_nCenterX, m_nCenterY);
    }

    m_nReleasedButtons = 0;
    m_nPressedButtons = 0;

    if (g_nMouseX != g_nPrevMouseX || g_nMouseY != g_nPrevMouseY) {
        CAppManager* pApp = g_pAppManager;
        pApp->m_nLastInputTime = g_pExoBase->m_pTimer->GetTime();
        m_nPressedButtons |= 0x20;
    }

    if (pInput) {
        for (int i = 0; i <= 2; ++i) {
            switch (pInput->m_aButtons[i].m_nState) {
            case 1:
                m_nPressedButtons |= (1 << i);
                break;
            case 2:
                m_nReleasedButtons |= (1 << i);
                break;
            case 3:
                m_nHeldButtons |= (1 << i);
                break;
            }
        }

        m_nWheelDelta = pInput->m_nWheelUp + pInput->m_nWheelDown;
        if (m_nWheelDelta != 0) {
            m_nPressedButtons |= 0x10;
        }

        unsigned char* pKeys = g_pAppManager->m_aKeyState;
        m_nModifiers = 0;
        if ((pKeys[0x36] | pKeys[0x2a]) & 0x80) {
            m_nModifiers = 1;
        }
        if ((pKeys[0x9d] | pKeys[0x1d]) & 0x80) {
            m_nModifiers |= 2;
        }
        if ((pKeys[0xb8] | pKeys[0x38]) & 0x80) {
            m_nModifiers |= 4;
        }
    }

    if (m_nPressedButtons | m_nReleasedButtons) {
        if (g_pCaptureControl) {
            m_pHoverControl = g_pCaptureControl->GetControl();
        } else {
            g_pAppManager->m_pGuiManager->HitTest(m_nX, m_nY, &m_pHoverControl);
        }
    }
}
