#include "battle/atb_state.h"

#include "players/unreal_call.h"

#include <Unreal/CoreUObject/UObject/Class.hpp>
#include <Unreal/UFunction.hpp>
#include <Unreal/UObject.hpp>
#include <Unreal/UObjectGlobals.hpp>

#include <cstdint>

namespace lss::battle::atb_state {

bool Ready(const void* character) noexcept
try
{
    using RC::Unreal::UFunction;
    using RC::Unreal::UObject;

    if (character == nullptr)
    {
        return false;
    }

    auto* actor = const_cast<UObject*>(static_cast<const UObject*>(character));
    auto* controllerField = actor->GetValuePtrByPropertyNameInChain<UObject*>(STR("BattleAIController"));
    UObject* controller = controllerField != nullptr ? *controllerField : nullptr;
    if (controller == nullptr)
    {
        return false;
    }

    // These functions are present on EndBattleAIController in the FF7 Remake SDK:
    // GetATB() and GetATBMax(), both returning int32.
    static UFunction* getAtb = RC::Unreal::UObjectGlobals::StaticFindObject<UFunction*>(
        nullptr, nullptr, L"/Script/EndGame.EndBattleAIController:GetATB");
    static UFunction* getAtbMax = RC::Unreal::UObjectGlobals::StaticFindObject<UFunction*>(
        nullptr, nullptr, L"/Script/EndGame.EndBattleAIController:GetATBMax");
    if (getAtb == nullptr || getAtbMax == nullptr ||
        getAtb->GetParmsSize() != sizeof(std::int32_t) ||
        getAtbMax->GetParmsSize() != sizeof(std::int32_t))
    {
        return false;
    }

    std::int32_t current = 0;
    std::int32_t maximum = 0;
    if (!players::GuardedProcessEvent(controller, getAtb, &current) ||
        !players::GuardedProcessEvent(controller, getAtbMax, &maximum))
    {
        return false;
    }

    return maximum > 0 && current >= maximum;
}
catch (...)
{
    return false;
}

}  // namespace lss::battle::atb_state
