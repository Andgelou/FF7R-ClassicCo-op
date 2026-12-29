#pragma once

// The game's own battle AI controller reports a party character's current and maximum ATB.
// Reflected at runtime so we do not vendor a second, generated game SDK into the mod.

namespace lss::battle::atb_state {

/// True only when the character's BattleAIController reports a nonzero maximum and a full ATB gauge.
/// Returns false when the character, controller, property, or reflected functions are unavailable.
/// Game thread only.
bool Ready(const void* character) noexcept;

}  // namespace lss::battle::atb_state
