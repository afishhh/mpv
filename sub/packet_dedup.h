#ifndef MP_SUB_PACKET_DEDUP_H
#define MP_SUB_PACKET_DEDUP_H

#include <stdint.h>

#include "demux/packet.h"

struct mp_seen_packet {
    int64_t sig;
    double pts;
    int animated; // -1 is unknown
};

struct mp_packet_dedup {
    struct mp_seen_packet *seen_packets;
    int num_seen_packets;
};

// Test if the packet with the given file position and pts was already consumed.
// Return false if the packet is new (and add it to the internal list), and
// return true if it was already seen. Packets without a file position are
// identified by a hash of their contents instead.
bool mp_check_packet_seen(void *ta_parent, struct mp_packet_dedup *state,
                          struct demux_packet *packet);

#endif
