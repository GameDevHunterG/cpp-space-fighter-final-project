#include "BossBioShip.h"
#include "Level.h"
#include "Weapon.h"
#include <iostream>

BossBioShip::BossBioShip() {
	SetSpeed(100);
	SetMaxHitPoints(12);
	SetCollisionRadius(120);
	isNextStage = false;
	m_pTexture = nullptr;
}

void BossBioShip::Hit(const float damage) {
	Ship::Hit(damage);//do damage to ship
	std::cout << "Thats a hit on the boss!\n";
	if (GetHitPoints() == 6) {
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
			if (cd_attack >= cd_s_attack) {
				SetInvulnurable();
				if (cd_fire >= cd_s_fire) {
					FireWeapons(TriggerType::Primary);
					cd_fire = 0;
				}
				else {
					cd_fire += gameTime.GetElapsedTime();
				}
				if (cd_attackDur >= cd_s_attackDur){
					cd_attack = 0;
				}
				else {
					cd_attackDur += gameTime.GetElapsedTime();
				}
			}
			else {
				SetInvulnurable(false);
				cd_attack += gameTime.GetElapsedTime();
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