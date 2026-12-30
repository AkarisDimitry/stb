#include "stb_ds.h"
#include "stb_perlin.h"
#include "stb_image.h"
#include <cmath>

int main()
{
    int* values = nullptr;
    arrput(values, 7);
    arrput(values, 42);
    const bool valid = arrlen(values) == 2 && values[1] == 42 &&
        std::isfinite(stb_perlin_noise3(1.2f, 3.4f, 5.6f, 0, 0, 0));
    arrfree(values);
    return valid ? 0 : 1;
}
