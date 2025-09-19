#pragma once
class Player;
class GameCamera : public IGameObject
{
public:
	GameCamera();
	~GameCamera();
	void Update();
	void CamaraPosManager();
	bool Start();
	Player* m_player;
	Vector3 m_toCameraPos;
};

