#include "camera.h"
#include "test.h"

/* Uses a 4 x 2 image so the numbers are easy to work out by hand:
 *   viewport 4 wide, 2 tall, at z = -1
 *   one pixel = 1 x 1 on the viewport
 *
 *   (-2, 1)  +-------+-------+-------+-------+  (2, 1)
 *            | (0,0) | (1,0) | (2,0) | (3,0) |
 *            +-------+-------+-------+-------+
 *            | (0,1) | (1,1) | (2,1) | (3,1) |
 *   (-2,-1)  +-------+-------+-------+-------+  (2,-1)
 */

#define EPS 1e-9

static void check_vec(Vec3 got, double x, double y, double z)
{
    CHECK_NEAR(got.x, x, EPS);
    CHECK_NEAR(got.y, y, EPS);
    CHECK_NEAR(got.z, z, EPS);
}

static void test_make_steps(void)
{
    Camera cam = camera_make(4, 2);
    check_vec(cam.origin, 0, 0, 0);
    check_vec(cam.pixel_du, 1, 0, 0);  /* one pixel right */
    check_vec(cam.pixel_dv, 0, -1, 0); /* one pixel down: y goes DOWN */
}

static void test_make_pixel00(void)
{
    /* Top-left corner (-2, 1, -1) plus half a pixel right and half down. */
    Camera cam = camera_make(4, 2);
    check_vec(cam.pixel00, -1.5, 0.5, -1);
}

static void test_ray_top_left(void)
{
    Camera cam = camera_make(4, 2);
    Ray r = camera_get_ray(&cam, 0, 0);
    check_vec(r.origin, 0, 0, 0);
    check_vec(r.direction, -1.5, 0.5, -1); /* up and to the left */
}

static void test_ray_bottom_right(void)
{
    /* The mirror image of the top-left ray. */
    Camera cam = camera_make(4, 2);
    Ray r = camera_get_ray(&cam, 3, 1);
    check_vec(r.direction, 1.5, -0.5, -1);
}

static void test_non_square_image(void)
{
    /* 16:9 catches integer division: 16 / 9 in ints is 1, not 1.777... */
    Camera cam = camera_make(16, 9);
    double viewport_w = 2.0 * 16.0 / 9.0;
    check_vec(cam.pixel_du, viewport_w / 16, 0, 0);
}

int main(void)
{
    RUN_TEST(test_make_steps);
    RUN_TEST(test_make_pixel00);
    RUN_TEST(test_ray_top_left);
    RUN_TEST(test_ray_bottom_right);
    RUN_TEST(test_non_square_image);
    return TEST_SUMMARY();
}
