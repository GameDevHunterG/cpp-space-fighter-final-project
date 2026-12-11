#include "BossProjectile.h"
#include "Level.h"

Texture *BossProjectile::s_pBossTexture = nullptr;

BossProjectile::BossProjectile()
{
	// this should send the boss projectile in the opposite direction of the player projectile
	SetDirection(Vector2::UNIT_Y);
	SetCollisionRadius(9);
}

void BossProjectile::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(s_pBossTexture, GetPosition(), Color::WHITE * alpha, s_pBossTexture->GetCenter());
	}
}

void BossProjectile::Activate(const Vector2& position, bool wasShotByPlayer) 
// wasShotPlayer is false by default; only pass position
{
	Projectile::Activate(position, wasShotByPlayer);
}