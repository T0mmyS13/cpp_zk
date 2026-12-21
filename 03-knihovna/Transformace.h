#pragma once

struct Podtrzitka {
    char Zmen(char c) const {
        if (c == ' ') { return '_'; }
        return c;
    }
};

struct VelkaPismena {
    char Zmen(char c) const {
        if (c >= 'a' && c <= 'z') { return c - 'a' + 'A'; }
        return c;
    }
};
