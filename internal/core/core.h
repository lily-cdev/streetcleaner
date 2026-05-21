#pragma once

#ifdef __ANDROID__
	#define debug false
	#define header void
	#include "raymob.h"
#elif defined(__linux__) || defined(_WIN32)
	#define debug true
	#define header int argc, char* argv[]
	#include <raylib.h>
#endif

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdarg.h>
#include <ctype.h>

#define frame_rate 60
#define enemy_max 64
#define bloodstain_max 1024
#define corpse_max 256
#define skin_max 7
#define corpse_frags 16
#define cooldown_max 0.5f
#define group_size 5
#define debug_x 360
#define debug_y 640
#define flash_max 0.2f
#define base_drag 600.0f
#define delta_max 0.9f
#define cycle_time 0.375f
#define max_health 7
#define crater_resolution 16
#define bullet_max 0.15f

#define max(A, B) ((A) > (B) ? (A) : (B))
#define min(A, B) ((A) < (B) ? (A) : (B))
#define sqr(A) ((A) * (A))
#define clamp(A, B, C) ((A) < (B) ? (B) : ((A) > (C) ? (C) : (A)))

typedef enum {
	W_Rifle,
	W_Strike
} Weapon;

extern float Scalar;
extern int Score;
extern Vector2 Window_Size;
extern float Cooldown;
extern bool Ejectable;
extern char City_Name[64];
extern Vector2 Player_Pos;
extern float Laser_Angle;
extern Vector2 Barrel_Pos;
extern Weapon Selected;
extern uint32_t State;
extern int Screen;
extern int Strike_Charges;
extern Vector2 Cursor_Pos;
extern Camera2D View;
extern int Bounces;
extern int Bullet_Cycle;
extern int Health;
extern float Y_Top;
extern float Y_Bottom;

enum Screens {
	S_Title,
	S_Game,
	S_Loss
};

enum Directions {
	Left,
	Up,
	Right,
	Down
};

typedef struct {
	Font Title;
	Font Subtitle;
	Font Mid;
	Font Small;
} FONTS;

extern FONTS Fonts;

float sqr_f(float Value);
void Tick_State();
void Setup_Fonts();