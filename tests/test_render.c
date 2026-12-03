#include "render.h"
#include "test.h"

#define EPS 1e-9

static void check_color(Vec3 got, double r, double g, double b)
{
    CHECK_NEAR(got.x, r, EPS);
    CHECK_NEAR(got.y, g, EPS);
    CHECK_NEAR(got.z, b, EPS);
}

static Ray ray_toward(double x, double y, double z)
{
    return (Ray){{0, 0, 0}, {x, y, z}};
}

static void test_sky_straight_up_is_blue(void)
{
    check_color(ray_color(ray_toward(0, 1, 0)), 0.5, 0.7, 1.0);
}

static void test_sky_straight_down_is_white(void)
{
    check_color(ray_color(ray_toward(0, -1, 0)), 1.0, 1.0, 1.0);
}

static void test_sky_horizon_is_halfway(void)
{
    /* y = 0 gives a = 0.5: halfway between white and blue. */
    check_color(ray_color(ray_toward(0, 0, -1)), 0.75, 0.85, 1.0);
}

static void test_sky_ignores_direction_length(void)
{
    /* A long direction must give the same color as a unit one. */
    check_color(ray_color(ray_toward(0, 5, 0)), 0.5, 0.7, 1.0);
}

int main(void)
{
    RUN_TEST(test_sky_straight_up_is_blue);
    RUN_TEST(test_sky_straight_down_is_white);
    RUN_TEST(test_sky_horizon_is_halfway);
    RUN_TEST(test_sky_ignores_direction_length);
    return TEST_SUMMARY();
}
