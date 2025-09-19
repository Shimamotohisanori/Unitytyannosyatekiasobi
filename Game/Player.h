#pragma once
class Shell;
class Game;
//プレイヤークラス。
class Player : public IGameObject
{
public:
	Player();
	~Player();
	//キャラの最初の位置の設定。
	bool Start()override;
	//更新処理。
	void Update();
	//描画処理。
	void Render(RenderContext& rc);
	//移動処理。
	void Move();
	//回転処理。
	void Rotation();
	//ステート管理。
	void ManageState();
	//アニメーションの再生。
	void PlayAnimation();
	const Vector3& GetPosition() const;
	void SetPosition(const Vector3& pos);
	//プレイヤーが弾を発射する用の関数
	void PlayerFire();

	//メンバ変数。
	ModelRender m_playerModelRender;	//モデルレンダ―。
	Vector3 m_playerPosition;			//座標。
	SoundSource* m_fireSE;// 発射音
	SoundSource* m_jumpSE;//ジャンプ音
	Shell* m_shell = nullptr; // Shellオブジェクトへのポインタ
	Game* m_game = nullptr; // Gameオブジェクトへのポインタ

	CharacterController m_playerCharacterController;  //キャラクターコントローラー。
	Vector3 m_playerMoveSpeed = Vector3::Zero; //移動速度。
	Vector3 m_playerInitialPosition; //初期位置
	Quaternion m_playerRotation;  //クォータニオン。

	bool m_isFire = false; //弾を撃ったかどうか。	
	bool m_isStar = false; //星を取ったかどうか。
	int m_shellCount = 0; //弾の上限数
	float m_coolTime = 0.5f;      // 0.5秒間撃てない
	float m_coolTimeCount = 0.0f; // 現在のクールタイム残り時間

	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Run,
		enAnimationClip_Jump,
		enAnimationClip_Num,
	};
	AnimationClip m_playerAnimationClips[enAnimationClip_Num];		//アニメーションクリップ。
	
	enum playerState //プレイヤーのステート(状態)を表す変数。
	{
		enPlayerState_Idle, //待機
		enPlayerState_Run, //歩き
		enPlayerState_Jump, //ジャンプ中

	};
	int m_playerState = enPlayerState_Idle; //プレイヤーの状態を表す変数。
	
};

