#include "BossBioShip.h"
#include "Level.h"
#include "Weapon.h"
#include <iostream>

BossBioShip::BossBioShip() {
	SetSpeed(100);
	SetMaxHitPoints(8);
	SetCollisionRadius(120);
	isNextStage = false;
	m_pTexture = nullptr;
}

void BossBioShip::Hit(const float damage) {
	Ship::Hit(damage);//do damage to ship
	std::cout << "Thats a hit on the boss!\n";
	if (GetHitPoints() == 4) {
		NextStage();
	}
	
	FireWeapons(TriggerType::Primary);
}

void BossBioShip::Update(const GameTime& gameTime) {

	if (m_delaySeconds > 0) {
		m_delaySeconds -= gameTime.GetElapsedTime();
		if (m_delaySeconds <= 0) {
			GameObject::Activate();
		}
	}

	if (IsActive()) {

		// Equation
		float t = gameTime.GetTotalTime(), k = 6.2831853f / m_T, vx = sinf(k * t) * m_w * k, vy = sinf(k * t * 2) * m_h * k;
		TranslatePosition(vx, vy);

		if (isNextStage) {
			if (gameTime.GetTotalTime() - m_TimeAtLastAttack > m_s2attackcd) {
				//SetInvulnurable();
				if (gameTime.GetTotalTime() - m_FireRate > m_TimeAtLastShot) {
					FireWeapons(TriggerType::Primary);
					m_TimeAtLastShot = gameTime.GetTotalTime();
				}
				if (gameTime.GetTotalTime() - m_TimeAtLastAttack > m_attackDuration) {
					//SetInvulnurable(false);
					m_TimeAtLastAttack = gameTime.GetTotalTime();
				}
			}
		}
		

		if (!IsOnScreen()) { Deactivate(); }
	}

	Ship::Update(gameTime);
}

void BossBioShip::NextStage() {
	GetCurrentLevel()->SpawnExplosion(this);
	isNextStage = true;
}

void BossBioShip::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(m_pTexture, GetPosition(), Color::WHITE * alpha, m_pTexture->GetCenter(), Vector2::ONE, Math::PI, 1);
	}
}

void BossBioShip::loadcontent(ResourceManager& resourceManager) {
	AudioSample* pAudio = resourceManager.Load<AudioSample>("Audio\\Effects\\Laser.wav");
	pAudio->SetVolume(0.5f);
	GetWeapon("Main Blaster")->SetFireSound(pAudio);
}

void BossBioShip::Initialize(const Vector2 position, const double delaySeconds)
{
	SetPosition(position.X, position.Y + 150);
	//SetPosition((Game::GetScreenWidth() * 0.5) + 50, 150);
	m_delaySeconds = delaySeconds;

	Ship::Initialize();
}