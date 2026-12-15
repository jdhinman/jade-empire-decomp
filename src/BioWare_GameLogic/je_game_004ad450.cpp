// Function: je_game_004ad450
// Address:  0x004ad450 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:05:27.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad450
/*
 * Notes:
 * Subsystem & Role: Area tile cleanup routine CAreaRenderManager::RemoveTileObjects in BioWare_GameLogic.cpp (VA 0x004ad450, 72 bytes, __thiscall). Detaches every tile's Aurora render object from the active CAuroraScene during area unload or visibility teardown, invoked by area cleanup at 0x0040eaa0.
 * 
 * Layout & Key Offsets: The manager stores a pointer to a contiguous array of 0x1B4-byte CAreaTileEntry records at offset +0x1C4 (m_pTiles), the active CAuroraScene* at offset +0x1C8 (m_pScene), and the signed tile count int32_t m_nTileCount at offset +0x20C. Within each 0x1B4-byte tile entry, the CAuroraObject* render node resides at offset +0x30.
 * 
 * Algorithm & Edge Cases: Caches m_pScene and exits immediately if it is NULL. Otherwise, iterates i from 0 while i < m_nTileCount (doing nothing if m_nTileCount <= 0), calling CAuroraScene::RemoveObject (VA 0x005ef650) on m_pTiles[i].m_pRenderObject. Re-reads m_pTiles and m_nTileCount each iteration in case RemoveObject mutates manager state.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy /G7) caches m_pScene in ebp, shrink-wraps edi and ebx inside the non-null and positive-count guards, strength-reduces the 0x1B4 byte stride in ebx, aligns the loop header with lea esp,[esp+0], and uses local pointer pTile to match the [ebx+eax*1+0x30] SIB operand order.
 */

#include "je_common.h"

class CAuroraObject;

class CAuroraScene {
public:
    void RemoveObject(CAuroraObject* pObject);
};

struct CAreaTileEntry {
    uint8_t m_pad00[0x30];
    CAuroraObject* m_pRenderObject;
    uint8_t m_pad34[0x180];
};

class CAreaRenderManager {
public:
    uint8_t m_pad00[0x1C4];
    CAreaTileEntry* m_pTiles;
    CAuroraScene* m_pScene;
    uint8_t m_pad1CC[0x40];
    int32_t m_nTileCount;

    void RemoveTileObjects();
};

void CAreaRenderManager::RemoveTileObjects() {
    CAuroraScene* pScene = m_pScene;
    if (pScene != 0) {
        for (int32_t i = 0; i < m_nTileCount; ++i) {
            CAreaTileEntry* pTile = &m_pTiles[i];
            pScene->RemoveObject(pTile->m_pRenderObject);
        }
    }
}
