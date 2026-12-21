#pragma once

// PREVODNIKY pro Transform a TransformAll.
// Kazdy ma metodu se stejnym jmenem Zmen: castka dovnitr, castka ven.

struct NaEura {
    unsigned int Zmen(unsigned int castka) const {
        return castka / 25;           // cela cisla: 830 / 25 = 33
    }
};

struct NaStovky {
    unsigned int Zmen(unsigned int castka) const {
        return castka / 100 * 100;    // 830 / 100 = 8, 8 * 100 = 800
    }
};
