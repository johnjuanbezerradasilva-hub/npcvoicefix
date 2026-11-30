#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include <stdint.h>

MYMODCFG(local.npcvoicefix, NPCVoiceFix, 1.0, user)

typedef void (*SpeechInit_t)(void* speechEntity, void* ped);
static SpeechInit_t SpeechInit = nullptr;

static void*    g_lastPed   = nullptr;
static uint16_t g_lastModel = 0xFFFF;

DECL_HOOKv(PlayerPed_ProcessControl, void* self)
{
    PlayerPed_ProcessControl(self);
    if(!SpeechInit || !self) return;

    uint16_t model = *(uint16_t*)((uintptr_t)self + 0x26);
    if(self == g_lastPed && model != g_lastModel)
    {
        SpeechInit((void*)((uintptr_t)self + 0x298), self);
    }
    g_lastPed   = self;
    g_lastModel = model;
}

extern "C" void OnModLoad()
{
    void* hGTASA = aml->GetLibHandle("libGTASA.so");
    if(!hGTASA) return;

    SpeechInit = (SpeechInit_t)aml->GetSym(hGTASA, "_ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity");
    void* pc   = (void*)aml->GetSym(hGTASA, "_ZN10CPlayerPed14ProcessControlEv");
    if(!SpeechInit || !pc) return;

    HOOKSYM(PlayerPed_ProcessControl, hGTASA, "_ZN10CPlayerPed14ProcessControlEv");
}
