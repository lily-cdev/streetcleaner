#include <environment.h>

Enemy Enemies[enemy_max] = { };
Glory_Text Glory_Texts[enemy_max] = { };
Bloodstain Blood[bloodstain_max] = { };
Corpse Corpses[corpse_max] = { };
int Bloodcursor = 0;

void Reset_Enemies() {
    memset(Enemies, 0, sizeof(Enemies));
    memset(Blood, 0, sizeof(Blood));
    Bloodcursor = 0;
}

void Add_Enemy() {
	Tick_State();
	for (int Counter = 0; Counter < enemy_max; Counter++) {
		if (!Enemies[Counter].Allocated) {
			Enemies[Counter].Pos.x = max(Scalar * 140.0f, ((State % (int)(720.0f - 140.0f)) + 140.0f) *
			Scalar);
			Tick_State();
			Enemies[Counter].Pos.y = ((-32) - (float)(State & 255)) * Scalar;
			Tick_State();
			Enemies[Counter].Allocated = true;
			Enemies[Counter].Marked = false;
			Tick_State();
			Enemies[Counter].Skin = State % skin_max;
			Tick_State();
			Enemies[Counter].Shielded = (State & 7) == 0;
			break;
		}
		Tick_State();
	}
}

void Kill_Enemy(int Index, float Angle) {
	if (Enemies[Index].Shielded) {
		Enemies[Index].Shielded = false;
	} else {
		Enemies[Index].Allocated = false;
		Blood[Bloodcursor].Allocated = true;
		Tick_State();
		for (int Counter = 0; Counter < 4; Counter++) {
			Blood[Bloodcursor].Particles[Counter].Pos.x = Enemies[Index].Pos.x +
				((float)(State & 15) - 8.0) * Scalar;
			Tick_State();
			Blood[Bloodcursor].Particles[Counter].Pos.y = Enemies[Index].Pos.y +
				((float)(State & 15) - 8.0) * Scalar;
			Tick_State();
			Blood[Bloodcursor].Particles[Counter].Radius = ((float)(State & 7) + 4.0) * Scalar;
			Tick_State();
		}
		Bloodcursor++;
		if (Bloodcursor >= bloodstain_max) {
			Bloodcursor = 0;
		}
		int Target = 0;
		for (int Counter = 0; Counter < corpse_max; Counter++) {
			if (!Corpses[Counter].Allocated) {
				Target = Counter;
				break;
			}
		}
		Corpses[Target].Pos = Enemies[Index].Pos;
		Tick_State();
		for (int Counter = 0; Counter < corpse_frags; Counter++) {
			Corpses[Target].Fragments[Counter].Pos = Enemies[Index].Pos;
			Corpses[Target].Fragments[Counter].Origin = Enemies[Index].Pos;
			Corpses[Target].Fragments[Counter].Velocity = Scalar * ((State % 200) + 100.0f);
			Tick_State();
			Corpses[Target].Fragments[Counter].Rotation = Angle + (float)(State % 75) - 37.5f;
			Tick_State();
		}
		Corpses[Target].Allocated = true;
		Target = 0;
		for (int C1 = 0; C1 < enemy_max; C1++) {
			if (!Glory_Texts[C1].Allocated) {
				Target = C1;
				break;
			}
		}
		Glory_Texts[Target].Pos = Enemies[Index].Pos;
		Glory_Texts[Target].Pos.y -= Scalar * 80;
		Tick_State();
		Glory_Texts[Target].Velocity = Scalar * ((State % 50) + 100.0f);
		Glory_Texts[Target].Max_Velocity = Glory_Texts[Target].Velocity;
		Glory_Texts[Target].Allocated = true;
		Score++;
		if (Score % 10 == 0) {
			Strike_Charges = min(Strike_Charges + 1, 10);
		}
		if ((Score & 63) == 0) {
			Health = min(Health + 1, max_health);
			Limiter = min(Limiter + 0.25f, 3.0f);
		}
	}
}