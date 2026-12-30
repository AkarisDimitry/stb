#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stb_image_write.h"
#include "stb_image_resize.h"
#include "stb_perlin.h"
#include "stb_rect_pack.h"

enum { width = 480, height = 270, atlas_width = 420, atlas_height = 270, count = 48 };
static const unsigned char palette[][3] = {
    {98, 128, 168}, {143, 190, 207}, {168, 231, 209}, {199, 185, 243},
    {248, 179, 209}, {255, 199, 173}, {242, 225, 164}
};

static void color(float value, unsigned char* pixel)
{
    float level = fmaxf(0.0f, fminf(0.9999f, value)) * 6.0f;
    int index = (int)level;
    float fraction = level - index;
    float line = fabsf(fraction - 0.5f);
    for (int channel = 0; channel < 3; ++channel) {
        float base = (1 - fraction) * palette[index][channel] + fraction * palette[index + 1][channel];
        pixel[channel] = (unsigned char)(base * (line < 0.025f ? 0.76f : 1.0f));
    }
}

static int write_frame(const char* directory, int frame, int total, unsigned char* pixels)
{
    const float phase = 6.28318530718f * frame / total;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float u = 5.0f * x / width + 0.55f * cosf(phase);
            float v = 3.0f * y / height + 0.55f * sinf(phase);
            float noise = stb_perlin_fbm_noise3(u, v, 0.7f, 2.0f, 0.5f, 5);
            color(0.5f + 0.80f * noise, pixels + 3 * (y * width + x));
        }
    }
    char path[4096];
    if (snprintf(path, sizeof(path), "%s/field-%03d.png", directory, frame) >= (int)sizeof(path))
        return 0;
    if (!stbi_write_png(path, width, height, 3, pixels, width * 3))
        return 0;

    // A real output from the historical stb_image_resize API.
    unsigned char thumbnail[120 * 68 * 3];
    if (!stbir_resize_uint8(pixels, width, height, 0, thumbnail, 120, 68, 0, 3))
        return 0;
    if (snprintf(path, sizeof(path), "%s/thumb-%03d.png", directory, frame) >= (int)sizeof(path))
        return 0;
    return stbi_write_png(path, 120, 68, 3, thumbnail, 120 * 3);
}

static int write_atlas(const char* directory)
{
    stbrp_rect rectangles[count];
    stbrp_node nodes[atlas_width];
    stbrp_context context;
    for (int i = 0; i < count; ++i) {
        rectangles[i].id = i;
        rectangles[i].w = 22 + (i * 37) % 48;
        rectangles[i].h = 18 + (i * 53) % 42;
    }
    stbrp_init_target(&context, atlas_width, atlas_height, nodes, atlas_width);
    stbrp_pack_rects(&context, rectangles, count);

    unsigned char* pixels = malloc(atlas_width * atlas_height * 3);
    if (!pixels)
        return 0;
    memset(pixels, 35, atlas_width * atlas_height * 3);
    char path[4096];
    if (snprintf(path, sizeof(path), "%s/atlas.csv", directory) >= (int)sizeof(path)) {
        free(pixels);
        return 0;
    }
    FILE* csv = fopen(path, "w");
    if (!csv) { free(pixels); return 0; }
    fputs("id,x,y,width,height,packed\n", csv);
    for (int i = 0; i < count; ++i) {
        stbrp_rect r = rectangles[i];
        fprintf(csv, "%d,%d,%d,%d,%d,%d\n", r.id, r.x, r.y, r.w, r.h, r.was_packed);
        if (!r.was_packed)
            continue;
        for (int y = r.y + 1; y < r.y + r.h - 1; ++y)
            for (int x = r.x + 1; x < r.x + r.w - 1; ++x)
                memcpy(pixels + 3 * (y * atlas_width + x), palette[r.id % 7], 3);
    }
    fclose(csv);
    int ok = snprintf(path, sizeof(path), "%s/atlas.png", directory) < (int)sizeof(path)
        && stbi_write_png(path, atlas_width, atlas_height, 3, pixels, atlas_width * 3);
    free(pixels);
    return ok;
}

int main(int argc, char** argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: stb_gallery EXISTING_OUTPUT_DIRECTORY FRAME_COUNT\n");
        return 2;
    }
    char* end;
    long frames = strtol(argv[2], &end, 10);
    if (*end || frames < 1 || frames > 1000)
        return 2;
    unsigned char* pixels = malloc(width * height * 3);
    if (!pixels)
        return 1;
    int ok = write_atlas(argv[1]);
    for (int i = 0; ok && i < frames; ++i)
        ok = write_frame(argv[1], i, (int)frames, pixels);
    free(pixels);
    return ok ? 0 : 1;
}
