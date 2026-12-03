#ifndef RENDER_H
#define RENDER_H

#include "camera.h"
#include "image.h"
#include "ray.h"

/* The main loop: for each pixel, get a ray from the camera, find its color,
 * and store it in the Image.
 *
 *   - Step 1: ray_color returns a sky gradient based on the ray direction.
 *   - Step 2: color by surface normal when a sphere is hit.
 *   - Step 3: several samples per pixel, recursive bounces with a max depth,
 *     gamma correction. See skills.md "Sampling and color".
 *   - Step 5: time the render. */

/* The color seen along ray r, as (r, g, b) in [0, 1]. */
Vec3 ray_color(Ray r);

/* Fills every pixel of img with the color of the camera's ray through it. */
void render(const Camera *cam, Image *img);

#endif
