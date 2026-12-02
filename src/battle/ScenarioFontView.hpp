#pragma once

#include "ScenarioData.hpp"
#include "assets/TextFontOwner.hpp"

namespace th105 {

// ScenarioData retains older field names for the same native font storage.
typedef char ScenarioFontConfigViewSize[
    sizeof(ScenarioEffectConfig128) == sizeof(TextFontConfig128) ? 1 : -1];
typedef char ScenarioFontConfigColorOffset[
    offsetof(ScenarioEffectConfig128, color_100) ==
    offsetof(TextFontConfig128, colors_100) ? 1 : -1];
typedef char ScenarioFontConfigHeightOffset[
    offsetof(ScenarioEffectConfig128, count_108) ==
    offsetof(TextFontConfig128, height_108) ? 1 : -1];
typedef char ScenarioFontOwnerViewSize[
    sizeof(ScenarioEffectOwner194) == sizeof(TextFontOwner194) ? 1 : -1];
typedef char ScenarioFontOwnerConfigOffset[
    offsetof(ScenarioEffectOwner194, config_00c) ==
    offsetof(TextFontOwner194, config_00c) ? 1 : -1];
typedef char ScenarioFontOwnerColorsOffset[
    offsetof(ScenarioEffectOwner194, colors_154) ==
    offsetof(TextFontOwner194, active_color_154) ? 1 : -1];

inline TextFontOwner194 &scenario_font_owner(ScenarioEffectOwner194 &owner)
{
    return *reinterpret_cast<TextFontOwner194 *>(&owner);
}

inline const TextFontConfig128 *scenario_font_config(
    const ScenarioEffectConfig128 *config)
{
    return reinterpret_cast<const TextFontConfig128 *>(config);
}

} // namespace th105
