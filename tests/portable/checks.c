#include <math.h>
#include <stdio.h>
#include <string.h>
#include "stb_image.h"
#include "stb_image_write.h"
#include "stb_image_resize.h"
#include "stb_perlin.h"
#include "stb_rect_pack.h"
#include "stb_ds.h"

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "Check failed: %s (line %d)\n", #condition, __LINE__); return 1; \
} } while (0)

int main(void)
{
    const unsigned char rgb[] = {255,0,0, 0,255,0, 0,0,255, 255,255,255};
    CHECK(stbi_write_png("portable-check.png", 2, 2, 3, rgb, 6));
    int width, height, components;
    unsigned char* image = stbi_load("portable-check.png", &width, &height, &components, 3);
    CHECK(image && width == 2 && height == 2 && components == 3);
    CHECK(memcmp(rgb, image, sizeof(rgb)) == 0);
    unsigned char resized[4 * 4 * 3];
    CHECK(stbir_resize_uint8(image, width, height, 0, resized, 4, 4, 0, 3));
    stbi_image_free(image);
    remove("portable-check.png");

    float a = stb_perlin_noise3(1.25f, 2.5f, 3.75f, 0, 0, 0);
    CHECK(isfinite(a) && a == stb_perlin_noise3(1.25f, 2.5f, 3.75f, 0, 0, 0));
    stbrp_context context;
    stbrp_node nodes[64];
    stbrp_rect rects[3] = {{.id=0,.w=32,.h=32}, {.id=1,.w=16,.h=16}, {.id=2,.w=16,.h=32}};
    stbrp_init_target(&context, 64, 64, nodes, 64);
    CHECK(stbrp_pack_rects(&context, rects, 3));
    for (int i = 0; i < 3; ++i) {
        stbrp_rect a_rect = rects[i];
        CHECK(a_rect.was_packed && a_rect.x + a_rect.w <= 64 && a_rect.y + a_rect.h <= 64);
        for (int j = i + 1; j < 3; ++j) {
            stbrp_rect b = rects[j];
            CHECK(a_rect.x + a_rect.w <= b.x || b.x + b.w <= a_rect.x ||
                  a_rect.y + a_rect.h <= b.y || b.y + b.h <= a_rect.y);
        }
    }

    int* array = NULL;
    for (int i = 0; i < 100; ++i)
        arrput(array, i * i);
    CHECK(arrlen(array) == 100 && array[99] == 9801);
    arrfree(array);
    return 0;
}
