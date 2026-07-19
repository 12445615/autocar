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
    Sr04CaptureState capture;
    float value = 0.0f;
    uint32_t rise = 0U;
    uint32_t fall = 0U;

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

    assert(sr04_capture_delta_ticks(19000U, 1000U, 20000U) == 2000U);
    assert(sr04_capture_delta_ticks(1000U, 3000U, 20000U) == 2000U);
    assert(!sr04_distance_is_valid(sr04_ticks_to_cm(12000U)));

    sr04_capture_state_init(&capture);
    sr04_capture_on_rise(&capture, 100U);
    sr04_capture_on_fall(&capture, 200U);
    assert(!sr04_capture_take(&capture, &rise, &fall));

    sr04_capture_arm(&capture);
    sr04_capture_on_fall(&capture, 200U);
    assert(!sr04_capture_take(&capture, &rise, &fall));
    sr04_capture_on_rise(&capture, 100U);
    sr04_capture_on_fall(&capture, 200U);
    assert(sr04_capture_take(&capture, &rise, &fall));
    assert(rise == 100U);
    assert(fall == 200U);
    assert(!sr04_capture_take(&capture, &rise, &fall));

    sr04_capture_on_rise(&capture, 300U);
    sr04_capture_on_fall(&capture, 400U);
    assert(!sr04_capture_take(&capture, &rise, &fall));
    sr04_capture_arm(&capture);
    sr04_capture_disarm(&capture);
    sr04_capture_on_rise(&capture, 500U);
    sr04_capture_on_fall(&capture, 600U);
    assert(!sr04_capture_take(&capture, &rise, &fall));

    return 0;
}
