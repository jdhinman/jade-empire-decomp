// Function: je_render_005f0e00
// Address:  0x005f0e00 (442 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:59:22.632Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f0e00
/*
 * Notes:
 * CAurScene::LoadVisibilityFile(const char* pszFilename) (Aurora_Renderer_D3D9.cpp, __thiscall) parses a BioWare Aurora `.vis` room visibility/adjacency text file and populates per-room visibility and adjacency lists on the active scene.
 * 
 * Parameters & Structures:
 * - `this` (`CAurScene*`): holds room array (`m_pRooms` at +0x48c, count at +0x490) and virtual `FindRoom(const char*)` at vtable slot +0x70 (index 28).
 * - `pszFilename` (`const char*`): base resource name opened with extension `".vis"` via the global ASCII stream reader (`AsciiStreamOpen(pszFilename, ".vis", 0, 1)`).
 * - `CAurRoom`: contains two `CAurRoomPtrArray` (`{ CAurRoom** m_pData; int m_nNum; }`) members: `m_aVisibleRooms` at offset +0x64 and `m_aAdjacentRooms` at offset +0x6c.
 * 
 * Algorithm & Side Effects:
 * 1. Clears existing visibility lists (`ClearVisibilityLists`) and adjacency lists (`ClearAdjacencyLists`) across all scene rooms.
 * 2. Opens the `.vis` stream; returns 0 immediately if missing/unreadable.
 * 3. Reads header lines with `AsciiStreamGetLine()` and parses `sscanf(pszLine, "%s%d", szRoomName, &nCount)`.
 * 4. If `_stricmp(szRoomName, "[adjacent]") == 0`, switches `bAdjacent` from false to true so subsequent room blocks populate `m_aAdjacentRooms` instead of `m_aVisibleRooms`.
 * 5. Looks up `pRoom = FindRoom(szRoomName)`; when `pRoom != NULL && nCount != 0`, loops `i = 0..nCount-1`, reading each child room name (`sscanf(pszLine, "%s", szChildName)`), resolving `pChild = FindRoom(szChildName)`, and appending `pChild` uniquely (`Count(pChild) == 0` -> `Add(pChild)` via `SetSize(m_nNum + 1)`).
 * 6. Closes the stream via `AsciiStreamClose(pStream, 0)` and returns 1.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /GS` allocates a 0x94-byte stack frame for two 64-byte char buffers (`szRoomName`, `szChildName`), scalars, and the `/GS` security cookie, inlines `Count` and `Add`, and tail-merges the shared `SetSize`+store path across both `bAdjacent` branches.
 */

extern "C" {
    int sscanf(const char* buffer, const char* format, ...);
    int _stricmp(const char* string1, const char* string2);
}

struct CAurVisStream;

CAurVisStream* AsciiStreamOpen(const char* pszFilename, const char* pszExt, int nUnknown1, int nUnknown2);
char* AsciiStreamGetLine();
void AsciiStreamClose(CAurVisStream* pStream, int nUnknown);

class CAurRoom;

struct CAurRoomPtrArray {
    CAurRoom** m_pData;
    int m_nNum;

    void SetSize(int nNewSize);

    int Count(CAurRoom* pRoom) {
        int nFound = 0;
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pData[i] == pRoom) {
                ++nFound;
            }
        }
        return nFound;
    }

    void Add(CAurRoom* pRoom) {
        SetSize(m_nNum + 1);
        m_pData[m_nNum - 1] = pRoom;
    }
};

class CAurRoom {
public:
    unsigned char m_pad00[0x64];
    CAurRoomPtrArray m_aVisibleRooms;
    CAurRoomPtrArray m_aAdjacentRooms;
};

class CAurScene {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual CAurRoom* FindRoom(const char* pszName);

    void ClearVisibilityLists();
    void ClearAdjacencyLists();
    int LoadVisibilityFile(const char* pszFilename);
};

int CAurScene::LoadVisibilityFile(const char* pszFilename) {
    bool bAdjacent = false;
    ClearVisibilityLists();
    ClearAdjacencyLists();

    CAurVisStream* pStream = AsciiStreamOpen(pszFilename, ".vis", 0, 1);
    if (!pStream) {
        return 0;
    }

    char* pszLine = AsciiStreamGetLine();
    while (pszLine) {
        char szRoomName[64];
        szRoomName[0] = '\0';
        int nCount = 0;
        sscanf(pszLine, "%s%d", szRoomName, &nCount);

        if (_stricmp(szRoomName, "[adjacent]") == 0) {
            bAdjacent = true;
        }

        CAurRoom* pRoom = FindRoom(szRoomName);
        if (pRoom && nCount) {
            for (int i = 0; i < nCount; ++i) {
                char szChildName[64];
                szChildName[0] = '\0';
                pszLine = AsciiStreamGetLine();
                sscanf(pszLine, "%s", szChildName);

                CAurRoom* pChild = FindRoom(szChildName);
                if (pChild) {
                    if (bAdjacent) {
                        if (!pRoom->m_aAdjacentRooms.Count(pChild)) {
                            pRoom->m_aAdjacentRooms.Add(pChild);
                        }
                    } else {
                        if (!pRoom->m_aVisibleRooms.Count(pChild)) {
                            pRoom->m_aVisibleRooms.Add(pChild);
                        }
                    }
                }
            }
        }

        pszLine = AsciiStreamGetLine();
    }

    AsciiStreamClose(pStream, 0);
    return 1;
}
