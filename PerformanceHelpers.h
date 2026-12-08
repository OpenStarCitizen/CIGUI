#pragma once

#include <CryCore/Profiling/CigProfile.h>

#define CIGUI_PROFILE_FUNCTION CIG_PROFILE_FUNCTION(EProfiledSubsystem::PROFILE_UI_TECH)
#define CIGUI_PROFILE_SECTION(name) CIG_PROFILE_SECTION(EProfiledSubsystem::PROFILE_UI_TECH, name)
