#include <mod/amlmod.h>
#include <mod/logger.h>

MYMOD(com.pal.gearshifter, GearShifterSA, 1.0, Pal)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->Info("GearShifterSA loaded!");
}