#include <stdio.h>

#include "camera.h"
#include "image.h"
#include "render.h"

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "out.ppm";
    const int width = 256;
    const int height = 144;

    Image img;
    if (image_create(&img, width, height) != 0) {
        fprintf(stderr, "error: could not allocate %dx%d image\n", width, height);
        return 1;
    }

    Camera cam = camera_make(width, height);
    render(&cam, &img);

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        perror(path);
        image_free(&img);
        return 1;
    }
    int rc = image_write_ppm(&img, f);
    if (fclose(f) != 0) {
        rc = -1;
    }
    image_free(&img);

    if (rc != 0) {
        fprintf(stderr, "error: failed writing %s\n", path);
        return 1;
    }
    printf("wrote %s (%dx%d)\n", path, width, height);
    return 0;
}
