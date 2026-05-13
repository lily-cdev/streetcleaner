#include <ui.h>
#define SHAKEINCREMENT 0.03f
float Shake_Delta = 0;
float Shake_Max = 0;
float Shake_Total = 0;
int Intensity = 0;
bool Subalternate = false;
bool Shaking = false;

void Stop_Shake() {
	View.target = (Vector2){ 0, 0 };
	Shake_Delta = 0;
	Shaking = false;
}

void Tick_Shake() {
	if (!Shaking) {
		return;
	}
	Shake_Delta += GetFrameTime();
	Shake_Total += GetFrameTime();
    if (Shake_Delta > SHAKEINCREMENT) {
        Shake_Delta = 0;
        Subalternate = !Subalternate;
		int Modifier = (Subalternate) ? 1 : -1;
		Tick_State();
		int Sub = ((State % (Intensity * 2)) - Intensity) * Modifier;
		View.target.x = (float)Sub * Modifier;
        Tick_State();
		Sub = ((State % (Intensity * 2)) - Intensity) * Modifier;
		View.target.y = (float)Sub * Modifier;
    }
	if (Shake_Total > Shake_Max) {
		Stop_Shake();
	}
}

void Start_Shake(int Subintensity, float Max) {
	Shake_Max = Max;
	Intensity = Subintensity;
	Shake_Total = 0;
	Shaking = true;
}