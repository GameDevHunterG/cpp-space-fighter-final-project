#pragma once

#include "Projectile.h"

class BossProjectile : public Projectile
{
public:
	BossProjectile();
	virtual ~BossProjectile() {  }

	virtual void Activate(const Vector2 &position, bool wasShotByPlayer = false );

	virtual void Draw(SpriteBatch& spriteBatch);

	static void SetBossTexture(Texture* pTexture) { s_pBossTexture = pTexture; }

private:
	static Texture* s_pBossTexture;

	bool m_wasShotByPlayer = false;
};

