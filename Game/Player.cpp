#include "stdafx.h"
#include "Player.h"
#include "Shell.h"
#include "Game.h"
#include "SoundManager.h"
namespace
{
	const char* PLAYER_MODEL_FILE_PATH = "Assets/modelData/unityChan.tkm";
	const char* PLAYER_IDLE_ANIMATION_FILE_PATH = "Assets/animData/idle.tka";
	const char* PLAYER_RUN_ANIMATION_FILE_PATH = "Assets/animData/run.tka";
	const char* PLAYER_JUMP_ANIMATION_FILE_PATH = "Assets/animData/jump.tka";

	const Vector3 PLAYER_HEAD_POSITION = { 0.0f, 60.0f, 0.0f };
	
	const float CHARACTERCONTROLLER_RADIUS = 25.0f;
	const float CHARACTERCONTROLLER_HEIGTH = 75.0f;
	const float COOLTIMECOUNT_LIMIT = 0.0f;
	const float COOLTIMESECOND = 1.0f;
	const float COOLTIMEMINUTE = 60.0f;
	const float FIRE_SE_VOLUME = 1.5f;
	const float GRAVITATIONAL_ACCELERATION = 9.8f;
	const float GRAVITY = 2.0f;
	const float JUMP_POWER = 1200.0f;
	const float STICK_MULTIPLICATION_VALUE = 720.0f;
	const float STICK_INPUT = 0.001f;
	const float MOVE_SECOND = 1.0f;
	const float MOVE_MINUTE = 60.0f;
	
	const int SHELLCOUNT_LIMIT = 1;
	const int GAME_TIMER_LIMIT = 1;
}
Player::Player()
{
	//アニメーションクリップをロードする。
	m_playerAnimationClips[enAnimationClip_Idle].Load(PLAYER_IDLE_ANIMATION_FILE_PATH);
	m_playerAnimationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_playerAnimationClips[enAnimationClip_Run].Load(PLAYER_RUN_ANIMATION_FILE_PATH);
	m_playerAnimationClips[enAnimationClip_Run].SetLoopFlag(true);
	m_playerAnimationClips[enAnimationClip_Jump].Load(PLAYER_JUMP_ANIMATION_FILE_PATH);
	m_playerAnimationClips[enAnimationClip_Jump].SetLoopFlag(false);
	//ユニティちゃんのモデルを読み込む。
	m_playerModelRender.Init(PLAYER_MODEL_FILE_PATH, m_playerAnimationClips, enAnimationClip_Num, enModelUpAxisY);

	//キャラコンを初期化する。
	m_playerCharacterController.Init(CHARACTERCONTROLLER_RADIUS, CHARACTERCONTROLLER_HEIGTH, m_playerPosition);

	m_game = FindGO<Game>("Game"); // Gameオブジェクトを取得

}

Player::~Player()
{
	DeleteGO(m_fireSE);
	DeleteGO(m_jumpSE);
}

bool Player::Start()
{
	m_playerInitialPosition = m_playerPosition;
	return true;
}

const Vector3& Player::GetPosition() const
{
	return m_playerPosition;
}

void Player::SetPosition(const Vector3& pos)
{
	m_playerPosition = pos;
	m_playerCharacterController.SetPosition(pos); // キャラクターコントローラーに反映
}

void Player::PlayerFire()
{
	//もしクールタイムが0より大きいならクールタイムを減らす。
	if (m_coolTimeCount > COOLTIMECOUNT_LIMIT)
	{
		m_coolTimeCount -= COOLTIMESECOND / COOLTIMEMINUTE; // クールタイムを減らす
	}

	//もしカウントが1になったらカウントリセット
	if (m_shellCount = SHELLCOUNT_LIMIT)
	{
		m_shellCount = 0; //弾の上限数をリセット
	}
	if (m_game->m_GameTimer > GAME_TIMER_LIMIT)
	{
		if (g_pad[0]->IsTrigger(enButtonB))
		{
			if (m_coolTimeCount <= COOLTIMECOUNT_LIMIT && m_shellCount < SHELLCOUNT_LIMIT)// Bボタンが押され、クールタイムが経過し、弾の上限数に達していない場合
			{
				//プレイヤーの座標を取得
				Vector3 playerPos = m_playerPosition;

				//頭上にオフセットを加える
				Vector3 shellPos = playerPos + Vector3(PLAYER_HEAD_POSITION);

				// Bボタンが押されたら新しい弾を生成

				m_isFire = true; //弾が発射されたらisFireをtrueにする。

				SoundManager* sound = FindGO<SoundManager>("SoundManager");
				m_fireSE = sound->PlayingSound(enSound_FireSE, false, FIRE_SE_VOLUME);
				m_shell = NewGO<Shell>(0, "Shell"); // Shellオブジェクトを生成
				m_shell->m_shellPosition = shellPos; // 弾の位置をプレイヤーの位置に設定

				m_shellCount++; //弾の上限数を増やす
				m_coolTimeCount = m_coolTime; // クールタイムをリセット
			}
		}

	}
}

//更新処理。
void Player::Update()
{
	//弾の発射処理
	PlayerFire();

	//移動処理。
	Move();

	//回転処理。
	Rotation();

	//ステート管理。
	ManageState();

	//アニメーションの再生。
	PlayAnimation();

	//絵描きさんの更新処理。
	m_playerModelRender.Update();
}

void Player::Move()
{
	//xzの移動速度を0.0fにする。
	m_playerMoveSpeed.x = 0.0f;
	m_playerMoveSpeed.z = 0.0f;

	//左スティックの入力量を取得。
	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	//カメラの前方向と右方向のベクトルを持ってくる。
	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();
	//y方向には移動させない。
	forward.y = 0.0f;
	right.y = 0.0f;

	//左スティックの入力量と720.0fを乗算。
	right *= stickL.x * STICK_MULTIPLICATION_VALUE;
	forward *= stickL.y * STICK_MULTIPLICATION_VALUE;

	//移動速度にスティックの入力量を加算する。
	m_playerMoveSpeed += right + forward;

	//地面に付いていたら。
	if (m_playerCharacterController.IsOnGround())
	{
		//重力を無くす。
		m_playerMoveSpeed.y = 0.0f;
		//Aボタンが押されたら。
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			SoundManager* sound = FindGO<SoundManager>("SoundManager");
			m_jumpSE = sound->PlayingSound(enSound_JumpSE, false);

			//ジャンプさせる。
			m_playerMoveSpeed.y = JUMP_POWER;
		}
	}
	//地面に付いていなかったら。
	else
	{
		//重力を発生させる。
		m_playerMoveSpeed.y -= GRAVITATIONAL_ACCELERATION * GRAVITY;
	}

	//キャラクターコントローラーを使って座標を移動させる。
	m_playerPosition = m_playerCharacterController.Execute(m_playerMoveSpeed, MOVE_SECOND / MOVE_MINUTE);

	//絵描きさんに座標を教える。
	m_playerModelRender.SetPosition(m_playerPosition);
}

void Player::Rotation()
{
	//xかzの移動速度があったら(スティックの入力があったら)。
	if (fabsf(m_playerMoveSpeed.x) >= STICK_INPUT || fabsf(m_playerMoveSpeed.z) >= STICK_INPUT)
	{
		//キャラクターの方向を変える。
		m_playerRotation.SetRotationYFromDirectionXZ(m_playerMoveSpeed);
		//絵描きさんに回転を教える。
		m_playerModelRender.SetRotation(m_playerRotation);
	}
}

//ステート管理。
void Player::ManageState()
{
	//地面に付いていなかったら。
	if (m_playerCharacterController.IsOnGround() == false)
	{
		//ステートを1(ジャンプ中)にする。
		m_playerState = enPlayerState_Jump;
		//ここでManageStateの処理を終わらせる。
		return;
	}

	//地面に付いていたら。
	//xかzの移動速度があったら(スティックの入力があったら)。
	if (fabsf(m_playerMoveSpeed.x) >= STICK_INPUT || fabsf(m_playerMoveSpeed.z) >= STICK_INPUT)
	{
		//ステートを(走り)にする。
		m_playerState = enPlayerState_Run;
	}
	//xとzの移動速度が無かったら(スティックの入力が無かったら)。
	else
	{
		//ステートを(待機)にする。
		m_playerState = enPlayerState_Idle;
	}
}

//アニメーションの再生。
void Player::PlayAnimation()
{
	//switch文。
	switch (m_playerState) {
		//プレイヤーステートが(待機)だったら。
	case enPlayerState_Idle:
		//待機アニメーションを再生する。
		m_playerModelRender.PlayAnimation(enAnimationClip_Idle);
		break;
		//プレイヤーステートが(ジャンプ中)だったら。
	case enPlayerState_Jump:
		//ジャンプアニメーションを再生する。
		m_playerModelRender.PlayAnimation(enAnimationClip_Jump);
		break;
		//プレイヤーステートが(走り)だったら。
	case enPlayerState_Run:
		//走りアニメーションを再生する。
		m_playerModelRender.PlayAnimation(enAnimationClip_Run);
		break;
	}
}

//描画処理。
void Player::Render(RenderContext& rc)
{
	//ユニティちゃんを描画する。
	m_playerModelRender.Draw(rc);
}