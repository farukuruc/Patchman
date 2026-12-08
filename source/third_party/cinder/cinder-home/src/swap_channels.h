#ifndef PATCHMAN_SWAP_CHANNELS_H
#define PATCHMAN_SWAP_CHANNELS_H
#include "mono_sum.h"
/* Move complete sample slots, including S24 padding. No arithmetic or gain. */
static inline int pm_swap_pcm(uint8_t* data, size_t frames, int format, int channels)
{
    int width=cm_sample_bytes(format);
    if (!data || !frames || channels!=2 || !width ||
        frames>SIZE_MAX/(2u*(size_t)width) || cm_looks_like_dop(data,frames,format)) return 0;
    for (size_t frame=0;frame<frames;frame++) {
        uint8_t* pair=data+frame*2u*(size_t)width;
        for (int byte=0;byte<width;byte++) {
            uint8_t saved=pair[byte];pair[byte]=pair[width+byte];pair[width+byte]=saved;
        }
    }
    return 1;
}
#endif
