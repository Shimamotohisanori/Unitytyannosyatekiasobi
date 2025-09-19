#include "stdafx.h"
#include "Shell.h"
#include "Player.h"
#include "Star.h"
#include "Game.h"
#include "SoundManager.h"
namespace
{
	const char* SHELL_MODEL_FILE_PATH = "Assets/modelData/Shell.tkm";

	const float SHELL_HIT_LENGTH = 250.0f;
	const float SHELL_LIFE_TIME = 2.0f;
	const float SHELL_LIFE_TIME_LIMIT = 0.0f;
}
Shell::Shell()
{

}

Shell::~Shell()
{
}

bool Shell::Start()
{
	// 初期化処理をここに実装
	m_shellModelRender.Init(SHELL_MODEL_FILE_PATH);
	m_shellModelRender.SetPosition(m_shellPosition); // 初期位置を設定
	for (int i = 0; i < _countof(STAR_INFOMATIONS); i++)
	{
		p_stars[i] = FindGO<Star>(STAR_INFOMATIONS[i].objectName.c_str());
	}
	p_player = FindGO<Player>("Player"); // プレイヤーオブジェクトを取得
	return true;
}
void Shell::Update()
{
	StarHitManager();

	m_shellModelRender.SetPosition(m_shellPosition); // モデルの位置を更新
	m_shellModelRender.Update();
}

void Shell::StarHitManager()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	
	//キャラの向いている方向に発射される
	m_shellMoveSpeed.z = deltaTime * m_shellSpeed; // 前方に移動
	m_shellPosition += m_shellMoveSpeed; // 弾の位置を更新

	m_lifeTime -= deltaTime; // 寿命を減らす
	
	for (int i = 0; i < p_stars.size(); i++)
	{

		if (p_player->m_isFire && p_stars[i] != nullptr)
		{
			Vector3 diff = m_shellPosition - p_stars[i]->m_starPosition;
			if (diff.Length() <= SHELL_HIT_LENGTH)
			{
				p_player->m_isStar = true; // プレイヤーが星を取った
				p_player->m_isFire = false; // プレイヤーの発射状態をリセット
				m_shellMoveSpeed = Vector3::Zero; // 寿命が尽きたら移動速度をリセット
				m_lifeTime = SHELL_LIFE_TIME; // 寿命を2に設定
				deltaTime = 0.0f; // 寿命が尽きたら時間をリセット
				SoundManager* sound = FindGO<SoundManager>("SoundManager");
				p_hitSE = sound->PlayingSound(enSound_HitSE, false);// ヒット音再生
				DeleteGO(p_stars[i]); // 星を削除
				DeleteGO(this); // 弾を削除
				break;
			}
		}
	}
	if (m_lifeTime <= SHELL_LIFE_TIME_LIMIT)
	{
		m_shellMoveSpeed = Vector3::Zero; // 寿命が尽きたら移動速度をリセット
		m_lifeTime = SHELL_LIFE_TIME; // 寿命を2に設定
		deltaTime = 0.0f; // 寿命が尽きたら時間をリセット
		p_player->m_isFire = false;
		// 寿命が尽きたら弾を削除
		DeleteGO(this);
	}

}

void Shell::Render(RenderContext& rc)
{
	// 描画処理をここに実装
	m_shellModelRender.Draw(rc);
	
}