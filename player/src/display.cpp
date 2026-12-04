#include "display.hh"
#include "frame.hh"
#include "logger.hh"
#include "screen.hh"
#include "deinterlace.hh"
#include <iostream>

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <utility>

struct Output {
    bool to_ppm = false;
    Screen screen;
    bool screen_ready = false;
    double next_time = 0;
    bool delay = false;
    Deinterlaceoptions deint;
    Frame prev;
    bool has_prev = false;
};

static double now_ms()
{
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

static void wait_until(double deadline)
{
    double remaining = deadline - now_ms();
    // std::cout << remaining << "\n";
    if (remaining > 0)
        std::this_thread::sleep_for(std::chrono::duration<double, std::milli>(remaining));
    else if (remaining < -1.0) // pas 0 car strop stricte
        fprintf(stderr, "[WARNING] image late by %.2f ms\n", -remaining);
    // on ne gere pas encore le cas du retard (à voir si on fait du frame dropping)
}

static void wait(double ms)
{
    if (ms > 0)
        std::this_thread::sleep_for(std::chrono::duration<double, std::milli>(ms));
}

int output_image(const Frame & frame, const std::string & name, double delay_ms, Output & out)
{
    std::vector<uint8_t> rgb;
    yuv_to_rgb(frame, rgb);

    if (out.to_ppm)
        return write_ppm(frame, rgb, "out_ppm/" + name + ".ppm") == 0 ? 0 : 1;

    if (!out.screen_ready) {
        if (screen_open(out.screen, frame.w, frame.yh) != 0)
            return 1;
        out.screen_ready = true;
        out.next_time = now_ms();
    }
    
    if (out.delay)
        wait_until(out.next_time);
    else
        wait(delay_ms);
    //wait_until(out.next_time);

    if (!screen_show(out.screen, rgb))
        return 2;

    out.next_time += delay_ms;

    return 0;
}

int interlaced_frame(const Frame & frame, int n, double delay_ms, const FrameFlags & fl, Output & out)
{
    int fields_in_order[3] = { 0, 1, 0 };
    if (fl.top_field_first != 1) {
        fields_in_order[0] = 1;
        fields_in_order[1] = 0;
        fields_in_order[2] = 1;
    }

    int nb_fields = 2;
    if (fl.repeat_first_field) // 3:2 pull down : first field shown again
        nb_fields = 3;

    for (int i = 0; i < nb_fields; i++)
    {
        Frame frame_out;
        if (out.deint.adaptive)
            adaptive(frame, out.prev, out.has_prev, fields_in_order[i], i == 0, out.deint, frame_out);
        else
            bob(frame, fields_in_order[i], frame_out);
        std::string name = std::to_string(n) + "_" + std::to_string(i);
        int ret = output_image(frame_out, name, delay_ms / 2, out);
        if (ret == 1 || ret == 2) {
            return ret;
        }
    }
    return 0;
}

int display(std::string dir, double delay_ms, bool to_ppm, bool relative_wait, std::vector<FrameFlags> flags, const ForcedFlags & forced, const Deinterlaceoptions & deint)
{
    Output out;
    out.to_ppm = to_ppm;
    out.delay = !relative_wait;
    out.deint = deint;
    int ret = 0;

    for (int n = 0; ret==0; n++) {
        std::string path = dir + std::to_string(n) + ".pgm";

        FILE * f = fopen(path.c_str(), "rb");
        if (f == NULL)
            break;  // plus d'image : fin de la sequence

        // printf("[Frame %d] %s\n", n, path.c_str());

        Frame frame;

        std::vector<uint8_t> data;
        int read_ret = check_pgm(f, frame, data);
        fclose(f);
        if (read_ret != 0)
        {
            ret = 1;
            break;
        }
        storeYUV(frame, data);

        std::string name = std::to_string(n);
        FrameFlags fl; 
        if (n < (int)flags.size())
            fl = flags[n];
        if (forced.progressive_frame != -1)
            fl.progressive_frame = forced.progressive_frame;
        if (forced.top_field_first != -1)
            fl.top_field_first = forced.top_field_first;
        if (forced.repeat_first_field != -1)
            fl.repeat_first_field = forced.repeat_first_field;

        if (fl.progressive_frame) // non-interlaced frame 
        {
            double d = delay_ms;
            if (fl.repeat_first_field) // 3:2 pull down
                d = delay_ms * 1.5;
            ret = output_image(frame, name, d, out);
        }
        else // interlaced frame
            ret = interlaced_frame(frame, n, delay_ms, fl, out);

        if (ret == 2) 
            break;
        if (ret != 0)
            break;

        out.prev = std::move(frame); // keep this frame for the next one (part D)
        out.has_prev = true;
    }

    if (out.screen_ready)
        screen_close(out.screen);

    return ret == 1;
}