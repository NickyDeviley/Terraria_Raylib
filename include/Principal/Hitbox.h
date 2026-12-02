#ifndef HITBOX_H
#define HITBOX_H

// EXP (Nicky): struct que representa as hitbox dos tiles e entidades
typedef struct GenericHitBox
{
	float X;
	float Y;
	float supD;
	float infE;
} Hitbox, PlayerHitbox, TileHitbox, MonsterHitbox, NPCHitbox, BossHitbox, AttackHitbox, ProjectileHitbox, EntityHitbox;


#endif