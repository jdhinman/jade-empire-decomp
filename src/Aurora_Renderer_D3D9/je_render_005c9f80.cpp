// Function: je_render_005c9f80
// Address:  0x005c9f80 (391 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:57:31.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9f80
/*
 * Notes:
 * Finalizes D3D9 stream state, optionally captures a numbered screenshot to disk, and presents the rendered swap chain frame (PresentFrameAndScreenShot, __cdecl, no parameters). Resets g_nActiveStreamSource to -1 and unbinds vertex stream 0 via g_pDX9State->m_pDevice (+0x5e8)->SetStreamSource(0, 0, 0, 0), checking the HRESULT against ..\commoninclude\Lti\Dx9_State.h line 0x99. When g_bTakeScreenShot is non-zero, fetches backbuffer 0 from g_pD3DDevice->GetBackBuffer(0, 0, 0, &pBackBuffer). On success, queries INI key [Game] ScreenShotJpg to select ".jpg" (format 1) or ".bmp" (format 0), probes sequential filenames "Screen%04i%s" starting at 1 with CreateFileA(OPEN_EXISTING) / CloseHandle until finding an unused slot, saves the surface with D3DXSaveSurfaceToFileA, logs success or failure via LogRenderMessage, and releases pBackBuffer. On GetBackBuffer failure, logs an error and reports the HRESULT against .\aurdxcore.cpp line 0x396f. Clears g_bTakeScreenShot and calls g_pD3DDevice->Present(0, 0, 0, 0). Compiler notes: /GS protects the 32-byte szFileName buffer.
 */

extern "C" int __cdecl sprintf(char* pBuf, const char* pFmt, ...);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* pFileName, unsigned int nAccess, unsigned int nShareMode, void* pSec, unsigned int nCreation, unsigned int nFlags, void* hTemplate);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IDirect3DSurface9 {
    virtual int __stdcall QueryInterface();
    virtual int __stdcall AddRef();
    virtual unsigned int __stdcall Release();
};

struct IDirect3DDevice9 {
    virtual int __stdcall Slot00();
    virtual int __stdcall Slot01();
    virtual int __stdcall Slot02();
    virtual int __stdcall Slot03();
    virtual int __stdcall Slot04();
    virtual int __stdcall Slot05();
    virtual int __stdcall Slot06();
    virtual int __stdcall Slot07();
    virtual int __stdcall Slot08();
    virtual int __stdcall Slot09();
    virtual int __stdcall Slot10();
    virtual int __stdcall Slot11();
    virtual int __stdcall Slot12();
    virtual int __stdcall Slot13();
    virtual int __stdcall Slot14();
    virtual int __stdcall Slot15();
    virtual int __stdcall Slot16();
    virtual int __stdcall Present(void* pSrcRect, void* pDstRect, void* hWnd, void* pDirtyRegion);
    virtual int __stdcall GetBackBuffer(unsigned int nSwapChain, unsigned int nBackBuffer, int nType, IDirect3DSurface9** ppBackBuffer);
    virtual int __stdcall Slot19();
    virtual int __stdcall Slot20();
    virtual int __stdcall Slot21();
    virtual int __stdcall Slot22();
    virtual int __stdcall Slot23();
    virtual int __stdcall Slot24();
    virtual int __stdcall Slot25();
    virtual int __stdcall Slot26();
    virtual int __stdcall Slot27();
    virtual int __stdcall Slot28();
    virtual int __stdcall Slot29();
    virtual int __stdcall Slot30();
    virtual int __stdcall Slot31();
    virtual int __stdcall Slot32();
    virtual int __stdcall Slot33();
    virtual int __stdcall Slot34();
    virtual int __stdcall Slot35();
    virtual int __stdcall Slot36();
    virtual int __stdcall Slot37();
    virtual int __stdcall Slot38();
    virtual int __stdcall Slot39();
    virtual int __stdcall Slot40();
    virtual int __stdcall Slot41();
    virtual int __stdcall Slot42();
    virtual int __stdcall Slot43();
    virtual int __stdcall Slot44();
    virtual int __stdcall Slot45();
    virtual int __stdcall Slot46();
    virtual int __stdcall Slot47();
    virtual int __stdcall Slot48();
    virtual int __stdcall Slot49();
    virtual int __stdcall Slot50();
    virtual int __stdcall Slot51();
    virtual int __stdcall Slot52();
    virtual int __stdcall Slot53();
    virtual int __stdcall Slot54();
    virtual int __stdcall Slot55();
    virtual int __stdcall Slot56();
    virtual int __stdcall Slot57();
    virtual int __stdcall Slot58();
    virtual int __stdcall Slot59();
    virtual int __stdcall Slot60();
    virtual int __stdcall Slot61();
    virtual int __stdcall Slot62();
    virtual int __stdcall Slot63();
    virtual int __stdcall Slot64();
    virtual int __stdcall Slot65();
    virtual int __stdcall Slot66();
    virtual int __stdcall Slot67();
    virtual int __stdcall Slot68();
    virtual int __stdcall Slot69();
    virtual int __stdcall Slot70();
    virtual int __stdcall Slot71();
    virtual int __stdcall Slot72();
    virtual int __stdcall Slot73();
    virtual int __stdcall Slot74();
    virtual int __stdcall Slot75();
    virtual int __stdcall Slot76();
    virtual int __stdcall Slot77();
    virtual int __stdcall Slot78();
    virtual int __stdcall Slot79();
    virtual int __stdcall Slot80();
    virtual int __stdcall Slot81();
    virtual int __stdcall Slot82();
    virtual int __stdcall Slot83();
    virtual int __stdcall Slot84();
    virtual int __stdcall Slot85();
    virtual int __stdcall Slot86();
    virtual int __stdcall Slot87();
    virtual int __stdcall Slot88();
    virtual int __stdcall Slot89();
    virtual int __stdcall Slot90();
    virtual int __stdcall Slot91();
    virtual int __stdcall Slot92();
    virtual int __stdcall Slot93();
    virtual int __stdcall Slot94();
    virtual int __stdcall Slot95();
    virtual int __stdcall Slot96();
    virtual int __stdcall Slot97();
    virtual int __stdcall Slot98();
    virtual int __stdcall Slot99();
    virtual int __stdcall SetStreamSource(unsigned int nStream, void* pStreamData, unsigned int nOffset, unsigned int nStride);
};

struct CDX9State {
    int m_nPad00[378];
    IDirect3DDevice9* m_pDevice;
};

extern CDX9State* g_pDX9State;
extern IDirect3DDevice9* g_pD3DDevice;
extern int g_nActiveStreamSource;
extern unsigned char g_bTakeScreenShot;

extern void __cdecl CheckD3DResult(int nHr, const char* pFile, int nLine);
extern void __cdecl LogRenderMessage(const char* pFmt, ...);
extern int __cdecl GetIniIntValue(const char* pSection, const char* pKey, int nDefault, int nMin, int nMax);
extern int __stdcall D3DXSaveSurfaceToFileA(const char* pDestFile, int nDestFormat, IDirect3DSurface9* pSrcSurface, void* pSrcPalette, void* pSrcRect);

void PresentFrameAndScreenShot() {
    void* hFile = (void*)-1;
    g_nActiveStreamSource = -1;
    int nHrStream = g_pDX9State->m_pDevice->SetStreamSource(0, 0, 0, 0);
    CheckD3DResult(nHrStream, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99);
    if (g_bTakeScreenShot != 0) {
        IDirect3DSurface9* pBackBuffer;
        int nIndex = 1;
        int nHr = g_pD3DDevice->GetBackBuffer(0, 0, 0, &pBackBuffer);
        if (pBackBuffer != 0) {
            const char* pExt = GetIniIntValue("Game", "ScreenShotJpg", 1, 0, 1) ? ".jpg" : ".bmp";
            int nFormat = (pExt == ".jpg") ? 1 : 0;
            char szFileName[32];
            do {
                if (hFile != (void*)-1) {
                    CloseHandle(hFile);
                }
                sprintf(szFileName, "Screen%04i%s", nIndex++, pExt);
                hFile = CreateFileA(szFileName, 0x80000000, 3, 0, 3, 0x80, 0);
            } while (hFile != (void*)-1);
            if (D3DXSaveSurfaceToFileA(szFileName, nFormat, pBackBuffer, 0, 0) < 0) {
                LogRenderMessage("ScreenShot: D3DXSaveSurfaceToFile() fails saving to file %s\n", szFileName);
            } else {
                LogRenderMessage("ScreenShot: Saved to file %s\n", szFileName);
            }
            pBackBuffer->Release();
        } else {
            LogRenderMessage("ScreenShot: GetBackBuffer() call failed!\n    ");
            CheckD3DResult(nHr, ".\\aurdxcore.cpp", 0x396f);
        }
        g_bTakeScreenShot = 0;
    }
    g_pD3DDevice->Present(0, 0, 0, 0);
}
