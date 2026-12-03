#ifndef CAMERA_H
#define CAMERA_H

#include "ray.h"

/* Camera: turns a pixel position into a ray.
 *
 * Step 1 (simple camera): sits at the origin and looks down -z. A viewport
 * 2 units tall sits at z = -1; each pixel's center is a point on it.
 *
 * The struct stores what is the same for every pixel, so camera_get_ray
 * only does the per-pixel part.
 *
 * Step 3: random offset inside the pixel (antialiasing).
 * Step 5: field of view, look-from / look-at, optional defocus blur.
 *   See skills.md "Camera". */

typedef struct {
    Vec3 origin;   /* where every ray starts */
    Vec3 pixel00;  /* center of pixel (0, 0), the top-left pixel */
    Vec3 pixel_du; /* step from one pixel center to the next one to the right */
    Vec3 pixel_dv; /* step from one pixel center to the next one down */
} Camera;

/* Builds a camera for an image of width x height pixels. */
Camera camera_make(int width, int height);

/* The ray from the camera through the center of pixel (x, y).
 * The direction is not normalized. */
Ray camera_get_ray(const Camera *cam, int x, int y);

#endif
