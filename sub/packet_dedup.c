#include "packet_dedup.h"

#include "mpv_talloc.h"

// 64-bit FNV-1a
static inline uint64_t hash_data(const unsigned char *data, size_t len)
{
    uint64_t hash = 0xcbf29ce484222325; // offset basis
    for (size_t n = 0; n < len; n++)
        hash = (hash ^ data[n]) * 0x100000001b3; // FNV prime
    return hash;
}

bool mp_check_packet_seen(void *ta_parent, struct mp_packet_dedup *state,
                          struct demux_packet *packet)
{
    int64_t sig = packet->pos >= 0 ? packet->pos
                                   : hash_data(packet->buffer, packet->len);
    int a = 0;
    int b = state->num_seen_packets;
    while (a < b) {
        int mid = a + (b - a) / 2;
        struct mp_seen_packet *seen_packet = &state->seen_packets[mid];
        if (sig == seen_packet->sig && packet->pts == seen_packet->pts) {
            packet->seen_pos = mid;
            return true;
        }
        if (sig > seen_packet->sig ||
            (sig == seen_packet->sig && packet->pts > seen_packet->pts)) {
            a = mid + 1;
        } else {
            b = mid;
        }
    }
    packet->seen_pos = a;
    MP_TARRAY_INSERT_AT(ta_parent, state->seen_packets, state->num_seen_packets, a,
                        (struct mp_seen_packet){sig, packet->pts, -1});
    return false;
}
