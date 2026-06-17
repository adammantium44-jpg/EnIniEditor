#include "logger.h"

static uintptr_t g_VanillaFuncPtr = 0;

// 2. O hook que o NOSSO plugin instala.
static void hk_StealerHook(RE::BSTEventSource<RE::InputEvent*>* a_dispatcher, RE::InputEvent** a_events) {
    // Esta é a função que chamamos para passar os eventos para a próxima pessoa na cadeia.
    // Como somos os primeiros, "próximo" é a função vanilla.
    auto OriginalFunc = (decltype(hk_StealerHook)*)g_VanillaFuncPtr;

    // Nós não fazemos nada, apenas passamos a chamada.
    return OriginalFunc(a_dispatcher, a_events);
}

// 3. Uma função que exportamos para que nosso segundo plugin (o Blocker) possa nos perguntar o endereço.
//    "__declspec(dllexport)" torna esta função pública para outros DLLs.
extern "C" __declspec(dllexport) uintptr_t GetVanillaFunctionPointer() { return g_VanillaFuncPtr; }

void OnMessage(SKSE::MessagingInterface::Message* message) {
    if (message->type == SKSE::MessagingInterface::kDataLoaded) {
        // Start
    }
    if (message->type == SKSE::MessagingInterface::kNewGame || message->type == SKSE::MessagingInterface::kPostLoadGame) {
        // Post-load
    }
}

SKSEPluginLoad(const SKSE::LoadInterface *skse) {

    SetupLog();
    logger::info("Plugin loaded");
    SKSE::Init(skse);
    REL::RelocationID hookLocation(67315, 68617);  // BSInputDeviceManager::PollInputDevices
    uintptr_t hookAddress = hookLocation.address() + REL::Relocate(0x7B, 0x7B, 0x81);

    // 5. Instale o hook. O trampoline nos retorna o endereço original (vanilla).
    SKSE::AllocTrampoline(14);
    auto& trampoline = SKSE::GetTrampoline();
    g_VanillaFuncPtr = trampoline.write_call<5>(hookAddress, hk_StealerHook);
    SKSE::GetMessagingInterface()->RegisterListener(OnMessage);
    return true;
}
