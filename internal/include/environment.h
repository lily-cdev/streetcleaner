#pragma once
#include <core.h>

typedef struct {
    Vector2 Pos;
    bool Allocated;
    bool Marked;
    bool Shielded;
    int Skin;
} Enemy;

typedef struct {
    Vector2 Pos;
    float Radius;
} Circle;

typedef struct {
    bool Allocated;
	Circle Particles[4];
} Bloodstain;

typedef struct {
    Vector2 Pos;
    float Velocity;
    float Max_Velocity;
    bool Allocated;
} Glory_Text;

typedef struct {
	Vector2 Pos;
    float Rotation;
    float Velocity;
    bool Allocated;
} Shell;

typedef struct {
	Vector2 Pos;
    Vector2 Origin;
    float Velocity;
    float Rotation;
} Corpse_Fragment;

typedef struct {
    Vector2 Pos;
    Corpse_Fragment Fragments[corpse_frags];
    bool Allocated;
} Corpse;

extern Enemy Enemies[enemy_max];
extern Glory_Text Glory_Texts[enemy_max];
extern Bloodstain Blood[bloodstain_max];
extern Corpse Corpses[corpse_max];
extern Shell Cartridge;
extern int Bloodcursor;

void Add_Enemy();
void Reset_Enemies();
void Kill_Enemy(int Index, float Angle);