#include <assert.h>
#include "../src/ShengKeyChords.h"

static void quiet(KEY_EVENTS e) {
    assert(!e.power_down && !e.power_up && !e.chord && !e.volume_changed);
}

int main(void) {
    uint64_t lease = (1000ULL << 2) | 3U;
    assert(chord_mask(lease, 12999) == 3 && chord_mask(lease, 13000) == 0);
    for (unsigned v = 1; v <= 2; v++) {
        CHORD_STATE s = {0};
        KEY_EVENTS e;
        quiet(keys_transition(&s, 0, 4, 3));
        e = keys_transition(&s, 4, 4 | v, 3);
        assert(e.chord == v && !e.power_down && !e.volume_changed);
        quiet(keys_transition(&s, 4 | v, 4 | v, 3));
        quiet(keys_transition(&s, 4 | v, v, 0));
        quiet(keys_transition(&s, v, 0, 0));
        e = keys_transition(&s, 0, 4 | v, v);
        assert(e.chord == v && !e.power_down && !e.volume_changed);
        quiet(keys_transition(&s, 4 | v, 4, v));
        quiet(keys_transition(&s, 4, 0, v));
        e = keys_transition(&s, 0, v, 3);
        assert(e.volume_changed && e.volume == v && !e.chord);
        e = keys_transition(&s, v, 0, 3);
        assert(e.volume_changed && !e.volume);
        quiet(keys_transition(&s, 0, 4, 3));
        e = keys_transition(&s, 4, 0, 0);
        assert(e.power_down && e.power_up && !e.chord);
        e = keys_transition(&s, 0, 4 | v, 3 ^ v);
        assert(!e.chord && e.volume_changed && e.volume == v);
        e = keys_transition(&s, 4 | v, 0, 3 ^ v);
        assert(e.power_down && e.power_up && e.volume_changed && !e.volume);
    }
    for (unsigned prev = 0; prev < 8; ++prev)
        for (unsigned cur = 0; cur < 8; ++cur) {
            CHORD_STATE s = {0};
            KEY_EVENTS e = keys_transition(&s, prev, cur, 0);
            assert(!e.chord && e.volume == (cur & 3));
            assert(e.volume_changed == !!((prev ^ cur) & 3));
            assert(e.power_down == !!(cur & ~prev & 4));
            assert(e.power_up == !!(prev & ~cur & 4));
        }
}
