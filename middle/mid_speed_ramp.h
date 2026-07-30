#ifndef _MID_SPEED_RAMP_H_
#define _MID_SPEED_RAMP_H_

static inline int speed_ramp_advance(
    int current, int target, int step, unsigned int updates)
{
    long change;
    long next;

    if ((step <= 0) || (updates == 0U) || (current == target)) {
        return current;
    }

    change = (long) step * (long) updates;
    if (current < target) {
        next = (long) current + change;
        return (next > target) ? target : (int) next;
    }

    next = (long) current - change;
    return (next < target) ? target : (int) next;
}

#endif
