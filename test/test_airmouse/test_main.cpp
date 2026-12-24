#include <unity.h>
#include "airmouse.h"

using namespace airmouse;

void setUp() {}
void tearDown() {}

void test_bias_is_average() {
    BiasEstimator b;
    b.add(1, 2, 3);
    b.add(3, 4, 5);
    TEST_ASSERT_EQUAL_INT(2, b.count());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 2.0f, b.x());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 3.0f, b.y());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 4.0f, b.z());
}

void test_bias_empty_is_zero() {
    BiasEstimator b;
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, b.x());
}

void test_deadzone_ignores_jitter() {
    Pointer p(15, 2);
    for (int i = 0; i < 1000; ++i) {
        Move m = p.update(1.9f, -1.9f, 0.01f);
        TEST_ASSERT_EQUAL_INT8(0, m.dx);
        TEST_ASSERT_EQUAL_INT8(0, m.dy);
    }
}

void test_turn_right_and_nose_up() {
    Pointer p(10, 0);
    Move m = p.update(100, -100, 0.01f);  // nose up, turning right
    TEST_ASSERT_EQUAL_INT8(10, m.dx);
    TEST_ASSERT_EQUAL_INT8(-10, m.dy);
}

void test_slow_motion_accumulates() {
    Pointer p(10, 0);
    int total = 0;
    for (int i = 0; i < 100; ++i) total += p.update(0, -3, 0.01f).dx;
    TEST_ASSERT_INT_WITHIN(1, 30, total);  // 3 deg/s * 1 s * 10
}

void test_output_is_clamped() {
    Pointer p(100, 0);
    Move m = p.update(-500, 500, 0.1f);
    TEST_ASSERT_EQUAL_INT8(-127, m.dx);
    TEST_ASSERT_EQUAL_INT8(127, m.dy);
}

void test_debounce_ignores_glitch() {
    Debouncer d(20);
    TEST_ASSERT_FALSE(d.update(true, 0));
    TEST_ASSERT_FALSE(d.update(false, 5));
    TEST_ASSERT_FALSE(d.update(false, 50));
    TEST_ASSERT_FALSE(d.pressed());
}

void test_debounce_press_and_release() {
    Debouncer d(20);
    TEST_ASSERT_FALSE(d.update(true, 100));
    TEST_ASSERT_TRUE(d.update(true, 120));
    TEST_ASSERT_TRUE(d.pressed());
    TEST_ASSERT_FALSE(d.update(false, 200));
    TEST_ASSERT_TRUE(d.update(false, 220));
    TEST_ASSERT_FALSE(d.pressed());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_bias_is_average);
    RUN_TEST(test_bias_empty_is_zero);
    RUN_TEST(test_deadzone_ignores_jitter);
    RUN_TEST(test_turn_right_and_nose_up);
    RUN_TEST(test_slow_motion_accumulates);
    RUN_TEST(test_output_is_clamped);
    RUN_TEST(test_debounce_ignores_glitch);
    RUN_TEST(test_debounce_press_and_release);
    return UNITY_END();
}
