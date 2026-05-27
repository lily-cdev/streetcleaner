#include <core.h>
#include <environment.h>
#include <ui.h>

bool Running = true;
bool Resetting = true;
int Score;
float Cooldown = 0;
float Scalar;
Vector2 Window_Size;
char City_Name[64];
Vector2 Player_Pos;
float Laser_Angle = 90;
Vector2 Barrel_Pos;
Weapon Selected = W_Rifle;
int Screen = S_Title;
uint32_t State = 0;
int Strike_Charges = 0;
Vector2 Cursor_Pos = { };
Camera2D View = { };
int Health = max_health;
int Bullet_Cycle = 0;
int Bounces = 0;
float Limiter = 0.9f;
float Y_Top = 0;
float Y_Bottom = 0;

FONTS Fonts = { };

void Tick_State() {
	State = (State * 2891336453u) + 747796405u;
	State ^= State >> 16;
}

float sqr_f(float Value) {
	return Value * Value;
}

void Recompute_Barrel() {
	float Forward_Length = Scalar * -47.0f;
	float Right_Offset = Scalar * -13.0f;
	float Radians = (Laser_Angle + 90) * DEG2RAD;
	float Cos_A = cosf(Radians);
	float Sin_A = sinf(Radians);
	Barrel_Pos = (Vector2){
		Player_Pos.x + (Forward_Length * Cos_A - Right_Offset * Sin_A),
		Player_Pos.y + (Forward_Length * Sin_A + Right_Offset * Cos_A)
	};
}

int main(header) {
	SetTargetFPS(frame_rate);
	InitWindow((debug) ? debug_x : 0, (debug) ? debug_y : 0, "streetcleaner");
	State = (uint32_t)(time(NULL) % UINT32_MAX);
	float Delta_Time = 0;
	Window_Size.x = GetScreenWidth();
	Scalar = Window_Size.x / 720.0f;
	Window_Size.y = GetScreenHeight();
	Player_Pos = (Vector2){ Scalar * 70, Window_Size.y * 0.5 };
	Y_Top = Scalar * 164.0f;
	Y_Bottom = Scalar * 1004.0f;
	View.target = (Vector2){ };
	View.zoom = 1;
	Setup_Fonts();
	Preload_Assets();
	Recompute_Barrel();
	while(Running && !WindowShouldClose()) {
		switch (Screen) {
		case S_Title:
			Render_Title();
			if (IsGestureDetected(GESTURE_TAP)) {
				Screen = S_Game;
				Resetting = true;
			}
			break;
		case S_Loss:
			Render_Loss();
			if (IsGestureDetected(GESTURE_TAP)) {
				Screen = S_Title;
			}
			break;
		case S_Game:
			if (Resetting) {
				Stop_Shake();
				Score = 0;
				Reset_Title(City_Name, sizeof(City_Name));
				Reset_Enemies();
				Delta_Time = 7;
				Resetting = false;
				Strike_Charges = 3;
				memset(Blood, 0, sizeof(Bloodstain) * bloodstain_max);
				memset(Corpses, 0, sizeof(Corpse) * corpse_max);
				memset(Strikes, 0, sizeof(Strike) * enemy_max);
				memset(Craters, 0, sizeof(Crater) * enemy_max);
				memset(Glory_Texts, 0, sizeof(Glory_Text) * enemy_max);
				Health = max_health;
				Bullet_Delta = 0;
				Bullet_Cycle = 0;
				Flash_Delta = 0;
				Bounces = 1;
			}
			Render_All();
			bool Tapping = IsGestureDetected(GESTURE_TAP);
			if (Tapping && Selected == W_Strike && Cursor_Pos.y <= Scalar * 1160) {
				Fire();
			}
			if ((IsGestureDetected(GESTURE_DRAG) && GetTouchPointCount() > 0) || Tapping) {
				Cursor_Pos = GetTouchPosition(0);
				Laser_Angle = (atan2(Player_Pos.y - Cursor_Pos.y, Player_Pos.x - Cursor_Pos.x) * RAD2DEG) -
					90;
				Recompute_Barrel();
				if (Cursor_Pos.y > Scalar * 1160) {
					if (Tapping) {
						Selected = (Cursor_Pos.x < Window_Size.x * 0.5f) ? W_Rifle : W_Strike;
					}
				} else if (Cooldown <= 0) {
					if (Selected == W_Rifle) {
						Fire();
					}
				}
			}
			Delta_Time += GetFrameTime();
			if (Delta_Time >= 5.0f - fmin(Score * 0.01f, 3.0f)) {
				Delta_Time = 0;
				for (int Counter = 0; Counter < group_size; Counter++) {	
					Add_Enemy();
				}
			}
			for (int Counter = 0; Counter < enemy_max; Counter++) {
				if (Enemies[Counter].Allocated) {
					Enemies[Counter].Pos.y += (((Score * 0.75f) + 95.0f) * Scalar) * GetFrameTime();
					if (Enemies[Counter].Pos.y > Y_Bottom + Civilian.height) {
						Enemies[Counter].Allocated = false;
						Health--;
						if (Health <= 0) {
							Screen = S_Loss;
						}
					}
				}
			}
			if (Cooldown > 0) {
				Cooldown = max(Cooldown - (GetFrameTime() * Limiter), 0.0f);
			}
			break;
		default:
			break;
		}
	}
	Free_Assets();
	CloseWindow();
	return 0;
}