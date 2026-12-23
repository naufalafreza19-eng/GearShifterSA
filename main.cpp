#include <mod/amlmod.h>
#include <mod/logger.h>

MYMOD(com.pal.gearshifter, GearShifterSA, 2.2, Pal)
NEEDGAME(com.rockstargames.gtasa)

struct CRect { float left, top, right, bottom; };
struct CRGBA { unsigned char r, g, b, a; };

typedef void (*DrawRect_t)(const CRect&, const CRGBA&);
DrawRect_t DrawRect = nullptr;

DECL_HOOKv(HudDraw)
{
    HudDraw();
    if(DrawRect)
    {
        CRect box = { 520.0f, 80.0f, 610.0f, 220.0f };
        CRGBA green = { 0, 200, 0, 180 };
        DrawRect(box, green);
    }
}

ON_MOD_LOAD()
{
    void* hGame = aml->GetLibHandle("libGTASA.so");
    DrawRect = (DrawRect_t)aml->GetSym(hGame, "_ZN8CSprite2d8DrawRectERK5CRectRK5CRGBA");
    HOOKSYM(HudDraw, hGame, "_ZN4CHud4DrawEv");
    logger->Info("GearShifterSA v2.2 loaded, DrawRect=%p", (void*)DrawRect);
    aml->ShowToast(false, "GearShifterSA v2.2 loaded!");
}