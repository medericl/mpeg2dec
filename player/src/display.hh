#pragma once

#include <string>

#include "logger.hh"
#include "deinterlace.hh"

int display(std::string dir, double delay_ms, bool to_ppm, bool relative_wait, std::vector<FrameFlags> flags, const ForcedFlags & forced, const Deinterlaceoptions & deint);