#include <ui.h>

Texture2D Civilian;
Texture2D Background;
Texture2D Blast_Shelter;
Texture2D Sniper;
const Color Skins[skin_max] = {
	(Color){ 141, 85, 36, 255 },
	(Color){ 198, 134, 66, 255 },
	(Color){ 224, 172, 105, 255 },
	(Color){ 241, 194, 125, 255 },
	(Color){ 255, 219, 172, 255 },
	(Color){ 233, 183, 138, 255 },
	(Color){ 197, 132, 92, 255 }
};
float Angle;
Vector2 Start;

void Draw_Centered(const char* Text, Color Preset, int Y, Font Text_Font) {
	Vector2 Dimensions = MeasureTextEx(Text_Font, Text, Text_Font.baseSize, 1);
	DrawTextEx(Text_Font, Text, (Vector2){
		(Window_Size.x * 0.5f) - (Dimensions.x * 0.5f),
		Y * Scalar
	}, Text_Font.baseSize, 1, Preset);
}

Texture2D Load_Texture(const char* Path) {
	Image Temporary = LoadImage(Path);
	ImageResize(&Temporary, Temporary.width * Scalar * 0.5f, Temporary.height * Scalar * 0.5f);
	Texture2D Yield = LoadTextureFromImage(Temporary);
	UnloadImage(Temporary);
	return Yield;
}

void Preload_Assets() {
	Civilian = Load_Texture("civilian.png");
	Background = Load_Texture("background.png");
	Blast_Shelter = Load_Texture("shelter.png");
	Sniper = Load_Texture("sniper.png");
	SetTextureFilter(Sniper, TEXTURE_FILTER_BILINEAR);
}

void Free_Assets() {
	UnloadTexture(Civilian);
	UnloadTexture(Background);
	UnloadTexture(Blast_Shelter);
	UnloadTexture(Sniper);
}

void Render_Cartridges() {
	if (Cartridge.Allocated) {
		DrawRectanglePro((Rectangle) {
			Cartridge.Pos.x - (Scalar * 12),
			Cartridge.Pos.y - (Scalar * 3),
			Scalar * 24,
			Scalar * 6
		}, (Vector2) {
			Scalar * 12,
			Scalar * 3
		}, Cartridge.Rotation, BRASS);
		Cartridge.Pos.x += sin(Cartridge.Rotation * DEG2RAD) * Cartridge.Velocity * GetFrameTime();
		Cartridge.Pos.y -= cos(Cartridge.Rotation * DEG2RAD) * Cartridge.Velocity * GetFrameTime();
		if (Cartridge.Velocity > 0) {
			Cartridge.Velocity = fmax(Cartridge.Velocity - Scalar * GetFrameTime() * base_drag, 0.0f);
		}
		if (Cartridge.Pos.x < -Scalar * 24 || Cartridge.Pos.x > Window_Size.x + (Scalar * 24) ||
			Cartridge.Pos.y < -Scalar * 6 || Cartridge.Pos.y > Window_Size.y + (Scalar * 6)) {
			Cartridge.Allocated = false;
		}
	}
}

void Render_Corpses() {
	for (int Counter1 = 0; Counter1 < corpse_max; Counter1++) {
		if (!Corpses[Counter1].Allocated) {
			continue;
		}
		for (int Counter2 = 0; Counter2 < corpse_frags; Counter2++) {
			DrawLineEx(Corpses[Counter1].Fragments[Counter2].Origin, Corpses[Counter1].Fragments[
				Counter2].Pos, Scalar * 4.0f, BLOOD);
			Corpses[Counter1].Fragments[Counter2].Pos.x += sin(Corpses[Counter1].Fragments[
				Counter2].Rotation * DEG2RAD) * Corpses[Counter1].Fragments[Counter2].Velocity *
				GetFrameTime();
			Corpses[Counter1].Fragments[Counter2].Pos.y -= cos(Corpses[Counter1].Fragments[
				Counter2].Rotation * DEG2RAD) * Corpses[Counter1].Fragments[Counter2].Velocity *
				GetFrameTime();
			if (Corpses[Counter1].Fragments[Counter2].Velocity > 0) {
				Corpses[Counter1].Fragments[Counter2].Velocity = fmax(Corpses[Counter1].Fragments[
					Counter2].Velocity - Scalar * GetFrameTime() * base_drag, 0.0f);
			}
		}
	}
};

void Render_Blood() {
	for (int Counter = 0; Counter < bloodstain_max; Counter++) {
		if (Blood[Counter].Allocated) {
			for (int Particle = 0; Particle < 4; Particle++) {
				DrawCircle(Blood[Counter].Particles[Particle].Pos.x,
					Blood[Counter].Particles[Particle].Pos.y,
					Blood[Counter].Particles[Particle].Radius, BLOOD);
			}
		}
	}
}

void Render_Enemies() {
	for (int Counter = 0; Counter < enemy_max; Counter++) {
		if (Enemies[Counter].Allocated) {
			DrawTexture(Civilian, Enemies[Counter].Pos.x - (Civilian.width * 0.5), Enemies[Counter].Pos.y -
				(Civilian.height * 0.5), Skins[Enemies[Counter].Skin]);
			if (Enemies[Counter].Shielded) {
				for (int C1 = 0; C1 < Scalar * 8.0f; C1++) {
					DrawCircleLines(Enemies[Counter].Pos.x, Enemies[Counter].Pos.y, (Scalar * 32.0f) - C1,
						(Color) {
						125,
						249,
						255,
						(uint8_t)((1.0f - (C1 / (Scalar * 8.0f))) * 127)
					});
				}
			}
		}
	}
}

void Render_Glory_Texts() {
	for (int C1 = 0; C1 < enemy_max; C1++) {
		if (Glory_Texts[C1].Allocated) {
			float Alpha = (Glory_Texts[C1].Velocity / Glory_Texts[C1].Max_Velocity) * 255;
			Glory_Texts[C1].Pos.y -= Glory_Texts[C1].Velocity * GetFrameTime() * Scalar;
			Glory_Texts[C1].Velocity = Glory_Texts[C1].Velocity - (Scalar * GetFrameTime() * 90.0f);
			Vector2 Pos = MeasureTextEx(Fonts.Small, "+1", Fonts.Small.baseSize, 1);
			Pos.x = Glory_Texts[C1].Pos.x - (Pos.x * 0.5f);
			Pos.y = Glory_Texts[C1].Pos.y + (20.0f * Scalar);
			DrawTextEx(Fonts.Small, "+1", Pos, Fonts.Small.baseSize, 1, CARNAGE_PINK);
			if (Glory_Texts[C1].Velocity <= 0) {
				Glory_Texts[C1].Allocated = false;
			}
		}
	}
}

void Render_Flash() {
	if (Flash_Delta > 0) {
		Flash_Delta -= GetFrameTime();
		if (Flash_Delta < 0) {
			Flash_Delta = 0;
		}
		float Alpha = (float)(Flash_Delta / flash_max);
		DrawCircleV(Barrel_Pos, Scalar * 9, (Color){ 255, 127, 0, (uint8_t)(Alpha * 255) });
		DrawCircleV(Barrel_Pos, Scalar * 6, (Color){ 255, 255, 0, (uint8_t)(Alpha * 255) });
	}
}

void Render_Bullet() {
	if (Bullet_Cycle < Bounces) {
		if (Bullet_Cycle == 0) {
			Angle = Laser_Angle;
			Start = Barrel_Pos;
		}
		if (Bullet_Delta > 0) {
			Bullet_Delta -= GetFrameTime();
			Vector2 End = Start;
			int Struck = 0;
			while (Struck == 0) {
				End.x += sin(Angle * DEG2RAD) * Scalar * 3.0f;
				End.y -= cos(Angle * DEG2RAD) * Scalar * 3.0f;
				if (End.x < 0 || End.x > Window_Size.x) {
					Struck = 1;
				} else if (End.y < Y_Top || End.y > Y_Bottom) {
					Struck = 2;
				}
			}
			float Width = (max(Bullet_Delta, 0.0f) / bullet_max) * Scalar * 8.0f;
			DrawLineEx(Start, End, Width, CARNAGE_PINK);
			if (Bullet_Delta <= 0) {
				Bullet_Delta = 0;
				Bullet_Cycle++;
				if (Bullet_Cycle < Bounces) {
					Bullet_Delta = bullet_max;
					Start = End;
					float Mirroring_Angle = (Struck == 1) ? 0 : 90;
					Angle = fmodf((Mirroring_Angle * 2.0f) - Angle + 360.0f, 360.0f);
					Hitscan(Angle, Start);
				}
			}
		}
	}
}

void Render_Switch() {
	int Original_Y = Scalar * 1160;
	DrawRectangle(0, Original_Y - (Scalar * 30), Window_Size.x, Window_Size.y - Original_Y + (Scalar * 30),
		UIRIM);
	int Bar_Width = ((Score % 25) == 0) ? Window_Size.x : ((Score % 25) * 0.04f) * Window_Size.x;
	DrawRectangle(0, Scalar * 1130, Window_Size.x, Scalar * 30, UIEMPTY);
	DrawRectangle(0, Scalar * 1130, Bar_Width, Scalar * 30, UICORE);
	int Y = Scalar * 1200;
	char Texts[2][64] = { "14.5x114mm" };
	snprintf(Texts[1], sizeof(Texts[1]), "orbital strike [%i]", Strike_Charges);
	for (int Counter = 0; Counter < 2; Counter++) {
		int X = (Window_Size.x * 0.5f) + (Scalar * 16);
		Vector2 Dimensions = MeasureTextEx(Fonts.Small, Texts[Counter], Fonts.Small.baseSize, 1);
		if (Counter == 0) {
			X = (Window_Size.x * 0.5f) - Dimensions.x - (Scalar * 16);
		}
		Rectangle Box = {
			(Counter * Window_Size.x * 0.5f) + (Scalar * ((Counter == 0) ? 10.0f : 15.0f)),
			Original_Y + (Scalar * 10),
			(Window_Size.x * 0.5f) - (Scalar * ((Counter == 0) ? 5.0f : 20.0f)),
			Window_Size.y - Original_Y - (Scalar * 20)
		};
		DrawRectangle(Box.x, Box.y, Box.width, Box.height, UIEMPTY);
		float Sub_Width = (Counter == W_Rifle) ? 1.0f - (Cooldown / cooldown_max) : (Score % 10) * 0.1f;
		Sub_Width *= Box.width;
		if (Strike_Charges == 10 && Counter == W_Strike) {
			Sub_Width = Box.width;
		}
		if (Cooldown >= cooldown_max && Counter == W_Rifle) {
			Sub_Width = Box.width;
		}
		DrawRectangle(Box.x, Box.y, Sub_Width, Box.height, UICORE);
		DrawTextEx(Fonts.Small, Texts[Counter], (Vector2){
			Box.x + (Box.width * 0.5f) - (Dimensions.x * 0.5f),
			Box.y + (Box.height * 0.5f) - (Dimensions.y * 0.5f)
		}, Fonts.Small.baseSize, 1, (Selected == Counter) ? CARNAGE_PINK : BLACK);
	}
}

void Render_All() {
	Tick_Shake();
    BeginDrawing();
    ClearBackground(RAYWHITE);
	BeginMode2D(View);
	DrawTexture(Background, 0, Scalar * 140, WHITE);
	Render_Starbursts();
	Render_Blood();
	Render_Corpses();
	Render_Cartridges();
	float Half_X = Sniper.width * 0.5f;
	float Half_Y = Sniper.height * 0.5f;
	DrawTexturePro(Sniper, (Rectangle){ 0, 0, Sniper.width, Sniper.height }, (Rectangle){ Player_Pos.x,
		Player_Pos.y, Sniper.width, Sniper.height }, (Vector2){ Half_X, Half_Y }, Laser_Angle - 180, WHITE);
	Render_Enemies();
	Render_Glory_Texts();
	if (Selected == W_Rifle) {
		Render_Laser();
	}
	Render_Strike();
	Render_Bullet();
	Render_Flash();
	DrawTexture(Blast_Shelter, 0, Scalar * 140, WHITE);
	DrawRectangle(0, 0, Window_Size.x, Scalar * 155, WHITE);
	DrawRectangle(0, Scalar * 155, Window_Size.x, Scalar * 10, CARNAGE_PINK);
	DrawRectangle(0, Scalar * 120, (Health / (float)max_health) * Window_Size.x, Scalar * 35, BLOOD);
	char Buffer[64];
	time_t Time = time(NULL);
	struct tm *Present = localtime(&Time);
	snprintf(Buffer, sizeof(Buffer), "%s - Friday, 6:%02d AM", City_Name, Present->tm_min);
    Draw_Centered(Buffer, BLACK, 15, Fonts.Mid);
	snprintf(Buffer, sizeof(Buffer), "civilians killed: %i", Score);
	Draw_Centered(Buffer, BLACK, 65, Fonts.Small);
	DrawRectangle(0, Scalar * 1130, Window_Size.x, Window_Size.y, WHITE);
	DrawRectangle(0, Scalar * 1125, Window_Size.x, Scalar * 10, CARNAGE_PINK);
	Render_Switch();
	EndMode2D();
    EndDrawing();
}

void Render_Title() {
	char Title[] = "streetcleaner";
	Vector2 Title_Vec = MeasureTextEx(GetFontDefault(), Title, Fonts.Title.baseSize, 1);
	char Subtitle[] = "tap to start the massacre :D";
	Vector2 Subtitle_Vec = MeasureTextEx(GetFontDefault(), Subtitle, Fonts.Subtitle.baseSize, 1);
	BeginDrawing();
	ClearBackground(RAYWHITE);
	Draw_Centered(Title, CARNAGE_PINK, (Window_Size.y * 0.5f) - Title_Vec.y - 8, Fonts.Title);
	Draw_Centered(Subtitle, CARNAGE_PINK, (Window_Size.y * 0.5f) + Subtitle_Vec.y + 44, Fonts.Subtitle);
	EndDrawing();
}

void Render_Loss() {
	BeginDrawing();
	Draw_Centered("your defenses were breached.", CARNAGE_PINK, 300, Fonts.Small);
	Draw_Centered("Ridgeborn Mall is overrun.", CARNAGE_PINK, 350, Fonts.Small);
	char Killed[128];
	snprintf(Killed, sizeof(Killed), "you killed %i civilians.", Score);
	Draw_Centered(Killed, CARNAGE_PINK, 400, Fonts.Small);
	ClearBackground(RAYWHITE);
	EndDrawing();
}