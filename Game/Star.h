#pragma once
class Player;
class Star : public IGameObject
{
public:
	Star();
	~Star();
	bool Start();
	void Update();
	void Move();
	void Render(RenderContext& rc);

	ModelRender m_starModelRender;//星のモデルレンダー
	
	Vector3 m_starPosition;//星の位置
	
	Player* m_player;

	float m_starMoveSpeed = 5.0f;//星の移動速度
};

