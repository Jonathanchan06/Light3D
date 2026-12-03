#include "render.h"

Vec3 ray_color(Ray r)
{
    /* Sky gradient: white for rays pointing down, light blue for rays pointing up. */
    Vec3 unit = vec3_normalize(r.direction); /* y is now in -1..1 */
    double a = 0.5 * (unit.y + 1.0);         /* -1..1 becomes 0..1 */

    Vec3 white = {1.0, 1.0, 1.0};
    Vec3 blue = {0.5, 0.7, 1.0};

    /* Lerp: (1 - a) of white plus a of blue. */
    return vec3_add(vec3_scale(white, 1.0 - a), vec3_scale(blue, a));
}

void render(const Camera *cam, Image *img)
{
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            Ray r = camera_get_ray(cam, x, y);
            Vec3 c = ray_color(r);
            image_set_pixel(img, x, y, c.x, c.y, c.z);
        }
    }
}
