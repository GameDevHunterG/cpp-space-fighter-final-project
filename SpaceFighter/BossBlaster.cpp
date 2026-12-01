#include "BossBlaster.h"

void BossBlaster::Update(GameTime& gameTime)
{
	if (m_cooldown > 0) m_cooldown -= gameTime.GetElapsedTime();
}

BossProjectile* BossBlaster::GetBossProjectile()
{
	for (BossProjectile* pProjectile : *m_pProjectiles)
	{
		if (!pProjectile->IsActive()) return pProjectile;
	}

	return nullptr;
}

void BossBlaster::Fire(TriggerType triggerType)
{
	if (!IsActive()) return;
	if (!CanFire()) return;
	if (!triggerType.Contains(GetTriggerType())) return;

	BossProjectile* pProjectile = GetBossProjectile();
	if (!pProjectile) return;

	AudioSample* pAudio = GetFireSound();
	if (pAudio) pAudio->Play();

	pProjectile->Activate(GetPosition());
	m_cooldown = m_cooldownSeconds;
}