// Function: je_crt_0040a480
// Address:  0x0040a480 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:10:23.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a480
/*
 * Notes:
 * SetInputState at 0x0040a480 updates the GUI manager input mode stored at this+0x38. A zero argument first refreshes the current game object through the holder at this+0xac field +0x8. If the requested state already matches, the function returns immediately. Otherwise it queries scene state through this+0xa0; when the previous state is 0, or previous is 5 and the scene query is non-null, it posts a combat notification with flags 0x40000000. States 0 through 4 each emit an OutputDebugStringA label and call a method on the subobject at this+0xdc. State 5 is accepted by the range check and still stores the new mode. Values above 5 leave the mode unchanged.
 */

#include "je_common.h"
#include <windows.h>

struct CGameObject {
    void Refresh();
};

struct CServer {
    uint8_t pad00[0x8];
    CGameObject* m_pGameObject;
};

struct CScene {
    int Query();
};

struct CCombat {
    void PostCombatNotification(int a, int b, int c, int d);
};

struct CSub {
    void OnState0(int n);
    void OnState1();
    void OnState2();
    void OnState3();
    void OnState4();
};

struct CGui {
    uint8_t pad00[0x38];
    int m_nInputState;
    uint8_t pad3c[0xa0 - 0x3c];
    CScene* m_pScene;
    uint8_t padA4[0xac - 0xa4];
    CServer* m_pServer;
    uint8_t padB0[0xdc - 0xb0];
    CSub m_sub;
    void SetInputState(int nState);
};

void CGui::SetInputState(int nState) {
    if (nState == 0) {
        m_pServer->m_pGameObject->Refresh();
    }
    if (nState == m_nInputState) {
        return;
    }
    int nScene = m_pScene->Query();
    int nOld = m_nInputState;
    if (nOld == 0 || (nOld == 5 && nScene != 0)) {
        ((CCombat*)nScene)->PostCombatNotification(5, 0, -1, 0x40000000);
    }
    switch (nState) {
    case 0:
        OutputDebugStringA("state0");
        m_sub.OnState0(-1);
        break;
    case 1:
        OutputDebugStringA("state1");
        m_sub.OnState1();
        break;
    case 2:
        OutputDebugStringA("state2");
        m_sub.OnState2();
        break;
    case 3:
        OutputDebugStringA("state3");
        m_sub.OnState3();
        break;
    case 4:
        OutputDebugStringA("state4");
        m_sub.OnState4();
        break;
    case 5:
        break;
    default:
        return;
    }
    m_nInputState = nState;
}
