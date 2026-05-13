#pragma once
#include <core.h>
#include <colors.h>
#include <environment.h>

typedef struct {
    Vector2 Pos;
    float Delta;
    bool Allocated;
} Strike;

typedef struct {
    Vector2 Points[crater_resolution];
    Vector2 Center;
    bool Allocated;
} Crater;

extern Texture2D Civilian;
extern Texture2D Background;
extern Texture2D Blast_Shelter;
extern float Flash_Delta;
extern float Bullet_Delta;
extern Strike Strikes[enemy_max];
extern Crater Craters[enemy_max];

void Render_All();
void Reset_Title(char* Input, int Size);
void Fire();
void Render_Laser();
void Preload_Assets();
void Free_Assets();
void Eject_Cartridge();
void Render_Title();
void Render_Loss();
void Launch_Strike(bool Barrage);
void Render_Strike();
void Stop_Shake();
void Tick_Shake();
void Add_Starburst(Vector2 Pos);
void Render_Starbursts();
void Hitscan(float Angle, Vector2 Pos);
void Start_Shake(int Subintensity, float Max);