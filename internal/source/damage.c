#include <ui.h>
Crater Craters[enemy_max];

void Add_Starburst(Vector2 Pos) {
	int Index = 0;
    for (int C1 = 0; C1 < enemy_max; C1++) {
		if (!Craters[C1].Allocated) {
			Index = C1;
			break;
		}
    }
	Craters[Index].Allocated = true;
	for (int C1 = 0; C1 < crater_resolution; C1++) {
		Tick_State();
		int Radius = (State % (int)(Scalar * 32)) + (Scalar * 8);
		Tick_State();
		int Angle = ((360 / crater_resolution) * C1) + (State % 15);
		Craters[Index].Points[C1].x = Pos.x + cosf(Angle * DEG2RAD) * Radius;
		Craters[Index].Points[C1].y = Pos.y + sinf(Angle * DEG2RAD) * Radius;
	}
	Craters[Index].Center = Pos;
}

void Render_Starbursts() {
	for (int C1 = 0; C1 < enemy_max; C1++) {
		if (Craters[C1].Allocated) {
			continue;
		}
		for (int C2 = 0; C2 < crater_resolution; C2++) {
			DrawTriangle(Craters[C1].Center, Craters[C1].Points[(C2 + 1) % crater_resolution], Craters[
				C1].Points[C2], DARKGRAY);
		}
	}
}