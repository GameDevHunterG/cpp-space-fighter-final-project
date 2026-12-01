#include "BossProjectile.h"

BossProjectile::BossProjectile()
{
	// this should send the boss projectile in the opposite direction of the player projectile
	SetDirection(Vector2::UNIT_Y);
	SetCollisionRadius(9);
}

void BossProjectile::Activate(const Vector2& position, bool wasShotByPlayer) 
// wasShotPlayer is false by default; only pass position
{
	Projectile::Activate(position, wasShotByPlayer);
}