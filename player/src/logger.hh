#pragma once

#include <string>
#include <vector>

struct FrameFlags {
    int progressive_frame = 0;
    int top_field_first = 1;
    int repeat_first_field = 0;
};

struct ForcedFlags {
    int progressive_frame = -1;
    int top_field_first = -1;
    int repeat_first_field = -1;
};

struct LogInfo {
    unsigned int frame_period = 25;
    std::vector<FrameFlags> flags;
};

bool read_logger(const std::string & log_path, LogInfo & info);
