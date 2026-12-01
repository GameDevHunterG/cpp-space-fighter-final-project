#pragma once

#include "Projectile.h"

class BossProjectile : public Projectile
{
public:
	BossProjectile();
	virtual ~BossProjectile() {  }

	virtual void Activate(const Vector2 &position, bool wasShotByPlayer = false );

private:
	bool m_wasShotByPlayer = false;
};

