#include <core.h>

void Setup_Fonts() {
    char Path[] = "cantarell-regular.ttf";
    Fonts.Title = LoadFontEx(Path, (int)(Scalar * 120), 0, 0);
    Fonts.Subtitle = LoadFontEx(Path, (int)(Scalar * 50), 0, 0);
    Fonts.Mid = LoadFontEx(Path, (int)(Scalar * 60), 0, 0);
    Fonts.Small = LoadFontEx(Path, (int)(Scalar * 50), 0, 0);
}