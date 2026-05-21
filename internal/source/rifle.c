#include <ui.h>
float Flash_Delta = 0;
float Bullet_Delta = 0;
Shell Cartridge = { };

void Eject_Cartridge() {
	Ejectable = false;
	Cartridge.Pos.x = Player_Pos.x;
	Cartridge.Pos.y = Player_Pos.y;
	Tick_State();
	Cartridge.Velocity = Scalar * ((State % 200) + 200.0f);
	Cartridge.Rotation = Laser_Angle + 90;
	Cartridge.Allocated = true;
}

void Hitscan(float Angle, Vector2 Pos) {
	for (int C1 = 0; C1 < enemy_max; C1++) {
		if (!Enemies[C1].Allocated) {
			continue;
		}
		float Enemy_Distance = sqrtf(sqr(Pos.x - Enemies[C1].Pos.x) + sqr(Pos.y - Enemies[C1].Pos.y));
		Vector2 Intercept = {
			Pos.x + cosf((Angle - 90) * DEG2RAD) * Enemy_Distance,
			Pos.y + sinf((Angle - 90) * DEG2RAD) * Enemy_Distance
		};
		float Difference = sqrtf(sqr(Intercept.x - Enemies[C1].Pos.x) + sqr(Intercept.y - Enemies[C1].Pos.y));
		if (Difference < (Civilian.width * 0.5f)) {
			Kill_Enemy(C1, Laser_Angle);
		}
	}
}

void Fire() {
	Cooldown = cooldown_max;
	if (Selected == W_Strike) {
		Launch_Strike(false);
		return;
	} else if (Selected == W_Rifle) {
		Flash_Delta = flash_max;
		Bullet_Delta = bullet_max;
		Bullet_Cycle = 0;
		Ejectable = true;
	}
	Hitscan(Laser_Angle, Barrel_Pos);
}

void Render_Laser() {
	int Gap = Scalar * 35;
	int Width = Scalar * 9;
	Vector2 Pos = Barrel_Pos;
	while (Pos.x > 0 && Pos.x < Window_Size.x && Pos.y > 0 && Pos.y < Window_Size.y) {
		Pos.x += cosf((Laser_Angle - 90) * DEG2RAD) * Gap;
		Pos.y += sinf((Laser_Angle - 90) * DEG2RAD) * Gap;
		DrawRectanglePro((Rectangle) { Pos.x - (Width * 0.5f), Pos.y - (Width * 0.5f), Width, Width },
			(Vector2) { Width * 0.5f, Width * 0.5f }, Laser_Angle, LASER);
	}
}