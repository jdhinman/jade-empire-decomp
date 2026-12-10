// Function: je_crt_0040e6c0
// Address:  0x0040e6c0 (342 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:58:56.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040e6c0
/*
 * Notes:
 * CAppManager::PlayMovie queues a cutscene or loading movie pair (video and audio resource references) onto the movie playback GUI panel (panel ID 0x41), initializing and activating that panel if it is not already open.
 * 
 * Signature & Parameters:
 * - this (ECX): CAppManager* accessing m_pObjectManager at offset +0xa0 (which holds m_pAudioStream at +0x124) and m_pGuiManager at offset +0xb4.
 * - sVideoName (esp+0x04): const CExoString& naming the video resource queued into CGuiMoviePanel::m_aVideoQueue (+0x10a0).
 * - sAudioName (esp+0x08): const CExoString& naming the paired audio resource queued into CGuiMoviePanel::m_aAudioQueue (+0x10ac).
 * 
 * Algorithm & Side Effects:
 * 1. Queries m_pGuiManager->GetPanel(0x41). If the movie panel already exists, it constructs a 16-byte CResRef from sAudioName, appends it to m_aAudioQueue (+0x10ac), and appends a CResRef built from sVideoName to m_aVideoQueue (+0x10a0), then returns.
 * 2. Otherwise, if m_pObjectManager->m_pAudioStream is non-null, it invokes virtual slot +0x10 (Stop) to halt background audio.
 * 3. If g_bInScene is set, it calls AurEndScene(1) to close the active Direct3D9 frame and clears g_bInScene.
 * 4. Creates panel 0x41 via CreatePanel(0x41, 0), enqueues both audio and video CResRefs, calls UpdateMovieState(0, 1), shows panel 0x41 via ShowPanel(0x41), and clears g_bRenderIdle.
 * 
 * Codegen Details:
 * Declaring CResRef rAudio(sAudioName) inside each if/else branch alongside an inline CGuiMoviePanel::AddVideo(const CExoString&) causes MSVC 7.1 to allocate two 16-byte CResRef slots plus the /GS security cookie (sub esp, 0x24) and reproduce both exact argument-evaluation orders and LEA addressing for +0x10ac / +0x10a0.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;
};

class CResRef {
public:
    char m_resRef[16];
    CResRef(const CExoString& sName);
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nArraySize;
    T* m_pElement;

    void Add(const T& element);
};

class CGuiMoviePanel {
public:
    int m_nPad0[1064];
    CExoArrayList<CResRef> m_aVideoQueue;
    CExoArrayList<CResRef> m_aAudioQueue;

    void AddAudio(const CResRef& rAudio) {
        m_aAudioQueue.Add(rAudio);
    }

    void AddVideo(const CExoString& sVideo) {
        CResRef rVideo(sVideo);
        m_aVideoQueue.Add(rVideo);
    }
};

class CGuiManager {
public:
    CGuiMoviePanel* GetPanel(int nPanelId);
    void CreatePanel(int nPanelId, int bParam);
    void ShowPanel(int nPanelId);
};

class CAudioStream {
public:
    virtual void Method0() = 0;
    virtual void Method4() = 0;
    virtual void Method8() = 0;
    virtual void MethodC() = 0;
    virtual void Stop() = 0;
};

class CGameObjectManager {
public:
    int m_nPad0[73];
    CAudioStream* m_pAudioStream;
};

extern int g_bInScene;
extern int g_bRenderIdle;

extern "C" void AurEndScene(int bPresent);
extern "C" void UpdateMovieState(int bForce, int bFlag);

class CAppManager {
public:
    int m_nPad0[40];
    CGameObjectManager* m_pObjectManager;
    int m_nPad1[4];
    CGuiManager* m_pGuiManager;

    void PlayMovie(const CExoString& sVideoName, const CExoString& sAudioName);
};

void CAppManager::PlayMovie(const CExoString& sVideoName, const CExoString& sAudioName) {
    if (m_pGuiManager->GetPanel(0x41) != 0) {
        CResRef rAudio(sAudioName);
        m_pGuiManager->GetPanel(0x41)->AddAudio(rAudio);
        m_pGuiManager->GetPanel(0x41)->AddVideo(sVideoName);
    } else {
        CAudioStream* pAudio = m_pObjectManager->m_pAudioStream;
        if (pAudio != 0) {
            pAudio->Stop();
        }
        if (g_bInScene != 0) {
            AurEndScene(1);
            g_bInScene = 0;
        }
        m_pGuiManager->CreatePanel(0x41, 0);
        CResRef rAudio(sAudioName);
        m_pGuiManager->GetPanel(0x41)->AddAudio(rAudio);
        m_pGuiManager->GetPanel(0x41)->AddVideo(sVideoName);
        UpdateMovieState(0, 1);
        m_pGuiManager->ShowPanel(0x41);
        g_bRenderIdle = 0;
    }
}
