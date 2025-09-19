#include "stdafx.h"
#include "Star.h"
#include "Player.h"
namespace
{
	const char* STAR_MODEL_FILE_PATH = "Assets/modelData/star.tkm";

	const float STAR_POS_LIMIT = 1250.0f;
}
Star::Star()
{
}

Star::~Star()
{
}

bool Star::Start()
{
	m_starModelRender.Init(STAR_MODEL_FILE_PATH);

	m_starModelRender.SetPosition(m_starPosition);
	return true;
}

void Star::Update()
{
	Move();

	m_starModelRender.SetPosition(m_starPosition);

	m_starModelRender.Update();
}

void Star::Move()
{
	m_starPosition.x += m_starMoveSpeed + g_gameTime->GetFrameDeltaTime();
	m_starModelRender.SetPosition(m_starPosition);

	if (m_starPosition.x >= STAR_POS_LIMIT)
	{
		DeleteGO(this);
	}
}

void Star::Render(RenderContext& rc)
{
	m_starModelRender.Draw(rc);
}
