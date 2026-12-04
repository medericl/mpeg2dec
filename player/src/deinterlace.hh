#pragma once

#include "frame.hh"

struct Deinterlaceoptions {
    bool adaptive = false;
    int threshold = 10;
    int block = 16;
    bool show_motion = false;
};

void bob(const Frame & in, int field, Frame & out);

bool block_moves(const Frame & cur, const Frame & prev, int field, int bx, int by, const Deinterlaceoptions & opt);

void adaptive(const Frame & cur, const Frame & prev, bool has_prev, int field, bool first_field, const Deinterlaceoptions & opt, Frame & out);
