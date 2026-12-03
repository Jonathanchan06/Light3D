#include "camera.h"

Camera camera_make(int width, int height)
{
    Camera cam = {0}; /* {0} sets every field to zero, so origin is (0,0,0) */

    /* 1. Viewport size: 2 units tall, and as wide as the image's shape needs
     *    so pixels come out square. The (double) avoids integer division. */
    double viewport_h = 2.0;
    double viewport_w = viewport_h * (double)width / height;

    /* 2. The viewport's edges as vectors (end corner - start corner).
     *    v points DOWN (-y): image rows go down, but the y axis points up. */
    Vec3 viewport_u = {viewport_w, 0, 0};  /* top edge, left to right */
    Vec3 viewport_v = {0, -viewport_h, 0}; /* left edge, top to bottom */

    /* 3. One pixel's step: the edge divided into width (or height) pieces. */
    cam.pixel_du = vec3_scale(viewport_u, 1.0 / width);
    cam.pixel_dv = vec3_scale(viewport_v, 1.0 / height);

    /* 4. Top-left corner: from the camera, 1 unit forward (-z), then back
     *    half the width (left) and half the height (up). */
    Vec3 forward = {0, 0, -1};
    Vec3 upper_left = vec3_add(cam.origin, forward);
    upper_left = vec3_sub(upper_left, vec3_scale(viewport_u, 0.5));
    upper_left = vec3_sub(upper_left, vec3_scale(viewport_v, 0.5));

    /*    Pixel (0,0)'s center is half a pixel right and half a pixel down
     *    from that corner. */
    Vec3 half_step = vec3_scale(vec3_add(cam.pixel_du, cam.pixel_dv), 0.5);
    cam.pixel00 = vec3_add(upper_left, half_step);

    return cam;
}

Ray camera_get_ray(const Camera *cam, int x, int y)
{
    /* 5. Start at pixel (0,0)'s center, step x pixels right and y pixels down. */
    Vec3 point = cam->pixel00;
    point = vec3_add(point, vec3_scale(cam->pixel_du, x));
    point = vec3_add(point, vec3_scale(cam->pixel_dv, y));

    return (Ray){cam->origin, vec3_sub(point, cam->origin)};
}
