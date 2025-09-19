#include "stdafx.h"
#include "GameCamera.h"
#include "Player.h"
namespace
{
	const Vector3 CAMERA_OFFSET_POS(0.0f, 100.0f, -800.0f);
	
	constexpr float CAMERA_NERA = 1.0f;
	constexpr float CAMERA_FAR = 100000.0f;
}
GameCamera::GameCamera()
{
}

GameCamera::~GameCamera()
{

}

bool GameCamera::Start()
{
	//注視点から視点までのベクトルを設定。
	m_toCameraPos.Set(CAMERA_OFFSET_POS);
	//プレイヤーのインスタンスを探す。
	m_player = FindGO<Player>("Player");

	//カメラのニアクリップとファークリップを設定する。
	g_camera3D->SetNear(CAMERA_NERA);
	g_camera3D->SetFar(CAMERA_FAR);

	return true;
}

void GameCamera::Update()
{
	CamaraPosManager();
}

void GameCamera::CamaraPosManager()
{
	//カメラを更新。
	//注視点を計算する。
	Vector3 target = m_player->m_playerPosition;
	//プレイヤの足元からちょっと上を注視点とする。
	target.y += 180.0f;

	Vector3 toCameraPosOld = m_toCameraPos;

	//視点を計算する。
	Vector3 pos = target + m_toCameraPos;
	//メインカメラに注視点と視点を設定する。
	g_camera3D->SetTarget(target);
	g_camera3D->SetPosition(pos);

	//カメラの更新。
	g_camera3D->Update();
}
