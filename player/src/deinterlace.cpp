#include "frame.hh"
#include "deinterlace.hh"

#include <algorithm>
#include <cstdlib>

static void bob_plane(const std::vector<uint8_t>& src, std::vector<uint8_t>& dst, int w, int h, int field)
{
    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            if ((i + field) % 2 == 0)
                dst[i * w + j] = src[i * w + j];
            else
            {
                if (i + 1 < h)
                    dst[i * w + j] = src[(i + 1) * w + j];
                else
                    dst[i * w + j] = src[(i - 1) * w + j];
            }
        }
    }
}

void bob(const Frame& in, int field, Frame& out)
{
    out = in;
    bob_plane(in.Y, out.Y, in.w, in.yh, field);
    bob_plane(in.U, out.U, in.cw, in.ch, field);
    bob_plane(in.V, out.V, in.cw, in.ch, field);
}

bool block_moves(const Frame & cur, const Frame & prev, int field, int bx, int by, const Deinterlaceoptions & opt)
{
    if (prev.w != cur.w || prev.yh != cur.yh)
        return true;

    int x_end = std::min(bx + opt.block, cur.w);
    int y_end = std::min(by + opt.block, cur.yh);

    long sum = 0;
    long count = 0;

    for (int y = by; y < y_end; y++)
    {
        if ((y + field) % 2 != 0) 
            continue;
        for (int x = bx; x < x_end; x++)
        {
            int diff = cur.Y[y * cur.w + x] - prev.Y[y * cur.w + x];
            sum += std::abs(diff);
            count++;
        }
    }

    if (count == 0)
        return false;

    long res = sum / count;
    return res > opt.threshold;
}

static void weave(const std::vector<uint8_t> & src, std::vector<uint8_t> & dst, int w, int h, int field, int bx, int by, int size)
{
    int x_end = std::min(bx + size, w);
    int y_end = std::min(by + size, h);
    for (int y = by; y < y_end; y++)
    {
        if ((y + field) % 2 == 0)
            continue;
        for (int x = bx; x < x_end; x++)
        {
            dst[y * w + x] = src[y * w + x];
        }
    }
}

static void fill(std::vector<uint8_t> & plane, int w, int h, int bx, int by, int size, uint8_t value)
{
    int x_end = std::min(bx + size, w);
    int y_end = std::min(by + size, h);
    for (int y = by; y < y_end; y++)
    {
        for (int x = bx; x < x_end; x++)
        {
            plane[y * w + x] = value;
        }
    }
}

void adaptive(const Frame & cur, const Frame & prev, bool has_prev, int field, bool first_field, const Deinterlaceoptions & opt, Frame & out)
{
    bob(cur, field, out);
    if (!has_prev)
        return;
    if (prev.w != cur.w || prev.yh != cur.yh)
        return;

    const Frame & src = first_field ? prev : cur;

    int cblock = opt.block / 2; // chroma

    for (int by = 0; by < cur.yh; by += opt.block)
    {
        for (int bx = 0; bx < cur.w; bx += opt.block)
        {
            int cbx = bx / 2;
            int cby = by / 2;

            if (block_moves(cur, prev, field, bx, by, opt))
            {
                // moving zone -> keep the bob
                if (opt.show_motion) // paint in red for debug
                {
                    fill(out.U, out.cw, out.ch, cbx, cby, cblock, 90);
                    fill(out.V, out.cw, out.ch, cbx, cby, cblock, 240);
                }
            }
            else
            {
                // no moving zone -> reattach the two frames
                weave(src.Y, out.Y, out.w,  out.yh, field, bx,  by,  opt.block);
                weave(src.U, out.U, out.cw, out.ch, field, cbx, cby, cblock);
                weave(src.V, out.V, out.cw, out.ch, field, cbx, cby, cblock);
            }

        }
    }
}
