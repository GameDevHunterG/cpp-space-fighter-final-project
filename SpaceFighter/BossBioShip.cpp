#include "BossBioShip.h"
#include "Level.h"
#include "Weapon.h"

BossBioShip::BossBioShip() {
	SetSpeed(100);
	SetMaxHitPoints(8);
	SetCollisionRadius(30);
	isNextStage = false;
}

void BossBioShip::Hit(const float damage) {
	Ship::Hit(damage);//do damage to ship

	if (GetHitPoints() == 4) {
		NextStage();
	}

	Weapon* pWeapon = Ship::GetWeapon("Boss Weapon");//gets the weapon
	FireWeapons(TriggerType::Primary);
}

void BossBioShip::Update(const GameTime& gameTime) {
	if (IsActive()) {
		// Adjustments for boss movement
		float T = 3.0f;								// seconds for full trace
		float w = Game::GetScreenWidth()/4;			// one side width of trace
		float h = Game::GetScreenHeight()/9;		// highest height
		float xc = Game::GetScreenCenter().X;		// center x
		float baseline = Game::GetScreenHeight()/8;	// lowest height

		// Equation for height
		float x = xc - w * cosf((Math::PI * 2) * gameTime.GetTotalTime() / T), y = baseline - h * powf(sinf((Math::PI * 2) * gameTime.GetTotalTime() / T), 2);
		TranslatePosition(x, y);

		if (!IsOnScreen()) Deactivate();
	}

	Ship::Update(gameTime);
}

void BossBioShip::NextStage() {
	IsInvulnurable();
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
	m_pTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShip.png");

	AudioSample* pAudio = resourceManager.Load<AudioSample>("Audio\\Effects\\Laser.wav");
	pAudio->SetVolume(0.5f);
	GetWeapon("Main Blaster")->SetFireSound(pAudio);
}