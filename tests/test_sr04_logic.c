#include <assert.h>
#include <math.h>
#include <stdbool.h>

#include "../hardware/hw_sr04_logic.h"

static bool near(float actual, float expected, float tolerance)
{
    return fabsf(actual - expected) <= tolerance;
}

int main(void)
{
    Sr04Filter filter;
    float value = 0.0f;

    assert(near(sr04_ticks_to_cm(2307U), 100.0f, 0.1f));
    assert(!sr04_distance_is_valid(1.9f));
    assert(sr04_distance_is_valid(2.0f));
    assert(sr04_distance_is_valid(400.0f));
    assert(!sr04_distance_is_valid(400.1f));

    sr04_filter_init(&filter);
    assert(!sr04_filter_get(&filter, &value));

    assert(sr04_filter_add(&filter, 10.0f, &value));
    assert(near(value, 10.0f, 0.001f));

    assert(sr04_filter_add(&filter, 100.0f, &value));
    assert(near(value, 100.0f, 0.001f));

    assert(sr04_filter_add(&filter, 20.0f, &value));
    assert(near(value, 20.0f, 0.001f));

    assert(sr04_filter_add(&filter, 30.0f, &value));
    assert(sr04_filter_add(&filter, 40.0f, &value));
    assert(near(value, 30.0f, 0.001f));

    assert(!sr04_filter_add(&filter, 401.0f, &value));
    assert(near(value, 30.0f, 0.001f));

    sr04_filter_invalidate(&filter);
    assert(!sr04_filter_get(&filter, &value));

    assert(sr04_filter_add(&filter, 50.0f, &value));
    assert(sr04_filter_get(&filter, &value));

    return 0;
}
