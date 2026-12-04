#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string>
#include <vector>
#include "frame.hh"

int check_pgm(FILE * f, Frame & frame, std::vector<uint8_t> &data)
{
    int w;
    int h;
    int maxval;
    if (fscanf(f, "P5 %d %d %d", &w, &h, &maxval) != 3) {
        fprintf(stderr, "wrong format\n");
        return -1;
    }

    int yh = h*2/3;

    // fprintf(stderr, "header: w=%d h_pgm=%d h_image=%d\n", w, h, yh);
    fgetc(f); 
    data.resize(w * h);

    // check data
    if (fread(data.data(), 1, data.size(), f) != data.size()) {
        fprintf(stderr, "wrong format\n");
        return -1;
    }

    frame.w = w;
    frame.cw = w / 2;
    frame.h = h;
    frame.yh = yh; // height of luma (Y)
    frame.ch = h - yh; // height of the chroma (U / V)

    return 0;
}

void storeYUV(Frame & f, const std::vector<uint8_t> & data)
{
    f.Y.resize(f.w  * f.yh);
    f.U.resize(f.cw * f.ch);
    f.V.resize(f.cw * f.ch);
    // store Y
    for (int i = 0; i < f.w * f.yh; i++)
    {
        f.Y[i] = data[i];
    }

    // store U / V
    int i_u = 0;
    int i_v = 0;
    for (int y = f.yh; y < f.h; y++)
    {
        for (int x = 0; x < f.w; x++)
        {
            if (x < f.w / 2) {
                f.U[i_u] = data[y * f.w + x];
                i_u ++;
            }
            else
            {
                f.V[i_v] = data[y * f.w + x];
                i_v++;
            }
        }
    }
}

static uint8_t clamp(float x)
{
    if (x < 0)
        return 0;
    if (x > 255)
        return 255;
    else
        return (uint8_t)(x + 0.5f);
}

void yuv_to_rgb(const Frame & frame, std::vector<uint8_t> & rgb)
{
    rgb.resize(frame.w * frame.yh * 3);

    for (int y = 0; y < frame.yh; y++)
    {
        for (int x = 0; x < frame.w; x++)
        {
            // frame 
            // rgb[y * frame.w + x] = 
            int luma = frame.Y[y * frame.w + x];
            int cr = frame.V[(y / 2) * frame.cw + (x / 2)];
            int cb = frame.U[(y / 2) * frame.cw + (x / 2)];

            float r = 1.164 * (luma - 16) + 1.596 * (cr - 128);
            float g = 1.164 * (luma - 16) - 0.392 * (cb - 128)  - 0.813 * (cr - 128);
            float b = 1.164 * (luma - 16) + 2.017 * (cb - 128);

            int i = (y * frame.w + x) * 3;
            rgb[i + 0] = clamp(r);
            rgb[i + 1] = clamp(g);
            rgb[i + 2] = clamp(b);
        }
    }
}

int write_ppm(const Frame & frame, const std::vector<uint8_t> & rgb, std::string outpath)
{
    FILE * out = fopen(outpath.c_str(), "wb");
    if (out == NULL) {
        fprintf(stderr, "cannot open %s\n", outpath.c_str());
        return -1;
    }
    fprintf(out, "P6\n%d %d\n255\n", frame.w, frame.yh);
    fwrite(rgb.data(), 1, rgb.size(), out);
    fclose(out);
    return 0;
}