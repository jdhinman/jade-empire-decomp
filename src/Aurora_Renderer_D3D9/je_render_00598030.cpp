// Function: je_render_00598030
// Address:  0x00598030 (2565 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T22:09:43.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598030
/*
 * Notes:
 * Static initializer `SettingsSerializer::Init(const char* szAppName)` (0x00598030, 2,565 bytes) in Aurora_Renderer_D3D9.cpp (exact class and method name recovered from its `OutputDebugStringA` diagnostic `SettingsSerializer::Init(): Registry key not found!`). Resolves the executable directory via `GetModuleFileNameA(NULL, g_szIniFilePath, MAX_PATH)` (0x76ea78), finds the trailing `\` or `/` with `strrchr`, temporarily NUL-terminates it to call `SetCurrentDirectoryA`, restores the separator, and formats `<szAppName>.ini` (typically `JadeEmpire.ini`) after the slash. Opens `HKEY_LOCAL_MACHINE\Software\BioWare\JadeEmpire` with `KEY_ALL_ACCESS` (0xf003f) into `g_hRegistryKey` (0x76ec08) if not already open, logging and zeroing the handle on failure. Then executes 37 inlined calls to a `MigrateIniSetting(section, key, defaultVal)` helper that reads each integer from `g_szIniFilePath` via `GetPrivateProfileIntA` (hoisted into `esi` from the IAT) and, whenever `_stricmp(section, "Debug") != 0`, commits it through `WriteRegistryIntSetting` (0x00597ef0). Documents the complete list of 37 stock Jade Empire configuration keys and their hardcoded defaults across `[Difficulty]` (Combat=1, Minigame=1), `[Feedback]` (Subtitles=2, Rumble=1, MiniMapMode=1), `[Game]` (ShellChapter=1, SaveGameSortAscending=0, ScreenShotJpg=1, ClampFPS=1), `[Minigame]` (MGStatus=0, WeaponStatus=0), `[Debug]` (ShowFPS=0 — read from INI but skipped for registry write), `[Sound]` (EnviroFX=1, NoSound=0, volumes=80), and `[Render]` (D3DAdapter=0, Widescreen=0, ScrW=640, ScrH=480, DispFmt=1, Windowed=0, SkinSW=0, SoftShadows=1, FSAA=0, BloomLighting=1, FrameBufferFx=1, FocusTrails=1, ForceShader1=0, NoMovies=0, NoLogos=0, FontScale=50, AllowAtiFSAA=0, PresentImmediate=0, VertexOpt=1). Crucial reference for modern widescreen, FPS-unclamp (`ClampFPS=0`), and launcher/config mods.
 */

extern "C" {
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* hModule, char* lpFilename, unsigned long nSize);
__declspec(dllimport) int __stdcall SetCurrentDirectoryA(const char* lpPathName);
__declspec(dllimport) long __stdcall RegOpenKeyExA(void* hKey, const char* lpSubKey, unsigned long ulOptions, unsigned long samDesired, void** phkResult);
__declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char* lpAppName, const char* lpKeyName, int nDefault, const char* lpFileName);
char* strrchr(const char* s, int c);
int sprintf(char* buf, const char* fmt, ...);
int _stricmp(const char* s1, const char* s2);
void WriteRegistryIntSetting(const char* szSection, const char* szKey, int nValue, int nFlags);
}

extern char g_szIniFilePath[260];
extern void* g_hRegistryKey;

inline void MigrateIniSetting(const char* szSection, const char* szKey, int nDefault) {
    int nValue = GetPrivateProfileIntA(szSection, szKey, nDefault, g_szIniFilePath);
    if (_stricmp(szSection, "Debug") != 0) {
        WriteRegistryIntSetting(szSection, szKey, nValue, 0);
    }
}

struct SettingsSerializer {
    static void Init(const char* szAppName);
};

void SettingsSerializer::Init(const char* szAppName) {
    char szWorkingDir[260];
    GetModuleFileNameA(0, g_szIniFilePath, 0x104);
    char* pSlash = strrchr(g_szIniFilePath, '\\');
    if (!pSlash) {
        pSlash = strrchr(g_szIniFilePath, '/');
    }
    char cSaved = *pSlash;
    *pSlash = '\0';
    SetCurrentDirectoryA(g_szIniFilePath);
    *pSlash = cSaved;
    sprintf(pSlash + 1, "%s.ini", szAppName);

    if (!g_hRegistryKey) {
        if (RegOpenKeyExA((void*)0x80000002, "Software\\BioWare\\JadeEmpire", 0, 0xf003f, &g_hRegistryKey) != 0) {
            OutputDebugStringA("SettingsSerializer::Init(): Registry key not found!\r\n");
            g_hRegistryKey = 0;
        }
    }

    MigrateIniSetting("Difficulty", "Combat", 1);
    MigrateIniSetting("Difficulty", "Minigame", 1);
    MigrateIniSetting("Feedback", "Subtitles", 2);
    MigrateIniSetting("Feedback", "Rumble", 1);
    MigrateIniSetting("Feedback", "MiniMapMode", 1);
    MigrateIniSetting("Game", "ShellChapter", 1);
    MigrateIniSetting("Game", "SaveGameSortAscending", 0);
    MigrateIniSetting("Game", "ScreenShotJpg", 1);
    MigrateIniSetting("Game", "ClampFPS", 1);
    MigrateIniSetting("Minigame", "MGStatus", 0);
    MigrateIniSetting("Minigame", "WeaponStatus", 0);
    MigrateIniSetting("Debug", "ShowFPS", 0);
    MigrateIniSetting("Sound", "EnviroFX", 1);
    MigrateIniSetting("Sound", "NoSound", 0);
    MigrateIniSetting("Sound", "SoundFXVolume", 80);
    MigrateIniSetting("Sound", "MusicVolume", 80);
    MigrateIniSetting("Sound", "MovieVolume", 80);
    MigrateIniSetting("Sound", "VoiceVolume", 80);
    MigrateIniSetting("Render", "D3DAdapter", 0);
    MigrateIniSetting("Render", "Widescreen", 0);
    MigrateIniSetting("Render", "ScrW", 640);
    MigrateIniSetting("Render", "ScrH", 480);
    MigrateIniSetting("Render", "DispFmt", 1);
    MigrateIniSetting("Render", "Windowed", 0);
    MigrateIniSetting("Render", "SkinSW", 0);
    MigrateIniSetting("Render", "SoftShadows", 1);
    MigrateIniSetting("Render", "FSAA", 0);
    MigrateIniSetting("Render", "BloomLighting", 1);
    MigrateIniSetting("Render", "FrameBufferFx", 1);
    MigrateIniSetting("Render", "FocusTrails", 1);
    MigrateIniSetting("Render", "ForceShader1", 0);
    MigrateIniSetting("Render", "NoMovies", 0);
    MigrateIniSetting("Render", "NoLogos", 0);
    MigrateIniSetting("Render", "FontScale", 50);
    MigrateIniSetting("Render", "AllowAtiFSAA", 0);
    MigrateIniSetting("Render", "PresentImmediate", 0);
    MigrateIniSetting("Render", "VertexOpt", 1);
}
