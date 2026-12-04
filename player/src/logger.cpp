#include "logger.hh"

#include <cstdio>
#include <cstring>

bool read_logger(const std::string & log_path, LogInfo & info)
{
    FILE * log = fopen(log_path.c_str(), "r");
    if (log == NULL)
    {
        printf("logger : %s not found. frame period is set to 25 frames per second by default.\n", log_path.c_str());
        return false;
    }

    char line[256];
    while (fgets(line, sizeof(line), log) != NULL) {
        // frame period info
        unsigned int frame_period;
        if (sscanf(line, "[SEQUENCE] frame_period=%u", &frame_period) == 1)
        {
            info.frame_period = frame_period;
        }
        
        // frame info
        int n;
        int pf;
        int tff;
        int rff;
        if (sscanf(line, "[FRAME] frame=%d progressive_frame=%d top_field_first=%d repeat_first_field=%d", &n, &pf, &tff, &rff) == 4)
        {
            if (n >= (int)info.flags.size())
                info.flags.resize(n + 1);
            info.flags[n].progressive_frame = pf;
            info.flags[n].top_field_first = tff;
            info.flags[n].repeat_first_field = rff;
        }
    }

    fclose(log);
    return true;
}
