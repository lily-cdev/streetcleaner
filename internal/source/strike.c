#include <ui.h>
#define phase1_delta 0.09f
#define phase2_delta 0.175f
#define phase1_buffer 0.05f
#define explosion_radius 70
#define inner_glow (Color){ 255, 255, 0, 255 }
#define outer_glow (Color){ 255, 127, 0, 255 }

Strike Strikes[enemy_max] = { };

void Launch_Strike(bool Barrage) {
	if (Strike_Charges > 0 || Barrage) {
		int Target = 0;
		for (int C1 = 0; C1 < enemy_max; C1++) {
			if (!Strikes[C1].Allocated) {
				Target = C1;
				break;
			}
		}
		Strikes[Target].Allocated = true;
		if (Barrage) {
			float Buffersize = Scalar * explosion_radius * 2.0f;
			bool Picked = false;
			for (int C1 = 0; C1 < enemy_max; C1++) {
				if (Enemies[C1].Allocated && !Enemies[C1].Marked && Enemies[C1].Pos.y > (Scalar * 150) +
					Buffersize && Enemies[C1].Pos.y < (Scalar * 1050) - Buffersize) {
					Picked = true;
					Strikes[Target].Pos = Enemies[C1].Pos;
					Enemies[C1].Marked = true;
					break;
				}
			}
			if (!Picked) {
				Tick_State();
				Strikes[Target].Pos.x = clamp(State % (int)Window_Size.x, Buffersize, Window_Size.x -
					Buffersize);
				Tick_State();
				Strikes[Target].Pos.y = clamp(State % (int)Window_Size.y, (Scalar * 150) + Buffersize,
					(Scalar * 1050) - Buffersize);
			}
		} else {
			Strike_Charges--;
			if (Strike_Charges == 0) {
				Selected = W_Rifle;
			}
			Strikes[Target].Pos = Cursor_Pos;
		}
		Strikes[Target].Delta = 0;
		Start_Shake(7, 0.625f);
		Add_Starburst(Strikes[Target].Pos);
	}
}

void Kill_Circle(int Radius, int Index) {
	for (int C1 = 0; C1 < enemy_max; C1++) {
		if (Enemies[C1].Allocated) {
			float Distance = sqrtf(sqr_f(Enemies[C1].Pos.x - Strikes[Index].Pos.x) + sqr_f(Enemies[C1].Pos.y -
				Strikes[Index].Pos.y));
			if (Distance <= Radius) {
				Kill_Enemy(C1, atan2f(Enemies[C1].Pos.y - Strikes[Index].Pos.y, Enemies[C1].Pos.x - Strikes[
					Index].Pos.x) * RAD2DEG + 90.0f);
			}
		}
	}
}

void Render_Strike() {
	for (int C1 = 0; C1 < enemy_max; C1++) {
		if (!Strikes[C1].Allocated || Strikes[C1].Delta >= delta_max) {
			continue;
		}
		if (Strikes[C1].Delta >= delta_max) {
			Strikes[C1].Allocated = false;
			continue;
		}
		Strikes[C1].Delta += GetFrameTime();
		if (Strikes[C1].Delta >= delta_max) {
			Strikes[C1].Delta = delta_max;
		}
		if (Strikes[C1].Delta < phase1_delta + phase1_buffer) {
			Color Sublaser = LASER;
			float Alpha = min(255, (float)(Strikes[C1].Delta / phase1_delta) * 255);
			Sublaser.a = (uint8_t)Alpha;
			DrawRectangle(Strikes[C1].Pos.x - (Scalar * 4), 0, Scalar * 8, Strikes[C1].Pos.y - (
				Scalar * 4), Sublaser);
		}
		if (Strikes[C1].Delta < phase2_delta && Strikes[C1].Delta >= phase1_delta) {
			float Radius = explosion_radius * ((Strikes[C1].Delta - phase1_delta) / (phase2_delta -
				phase1_delta));
			float Alpha = min(255, ((Strikes[C1].Delta - phase1_delta) / (phase2_delta - phase1_delta)) * 500);
			Color Carrier = outer_glow;
			Carrier.a = (uint8_t)Alpha;
			DrawCircleV(Strikes[C1].Pos, Radius * Scalar, Carrier);
			Carrier = inner_glow;
			Carrier.a = (uint8_t)Alpha;
			DrawCircleV(Strikes[C1].Pos, (Radius * 0.9f) * Scalar, Carrier);
			Kill_Circle(Radius * Scalar, C1);
		}
		if (Strikes[C1].Delta < phase2_delta) {
			continue;
		}
		float Alpha = max(0, 255 - ((Strikes[C1].Delta - phase2_delta) / (delta_max - phase2_delta)) * 255);
		Color Carrier = outer_glow;
		Carrier.a = (uint8_t)Alpha;
		DrawCircleV(Strikes[C1].Pos, explosion_radius * Scalar, Carrier);
		Carrier = inner_glow;
		Carrier.a = (uint8_t)Alpha;
		DrawCircleV(Strikes[C1].Pos, (explosion_radius * 0.9f) * Scalar, Carrier);
		Kill_Circle(explosion_radius * Scalar, C1);
	}
}