#pragma once
class Star;
class Player;
class Game;
class Shell : public IGameObject
{
public:
	Shell();
	~Shell();
	bool Start();
	void Update();
	void Move();
	void Render(RenderContext& rc);
	void SetPosision(const Vector3& pos) { m_shellPosition = pos; } //位置を設定する関数。
	void StarHitManager();

	ModelRender m_shellModelRender; //モデルレンダ―。
	
	Vector3 m_shellPosition; //座標。
	Vector3 m_shellMoveSpeed = Vector3::Zero; //移動速度。
	
	float m_lifeTime = 1.0f; //弾の寿命
	float m_shellSpeed = 1200.0f; //弾の速度

private:
	Player* p_player = nullptr; // プレイヤーへのポインタ
	Game* p_game = nullptr; // Gameオブジェクトへのポインタ
	SoundSource* p_hitSE;// ヒット音
	
	std::array<Star*, 3> p_stars;//星を配列で持つ
};

