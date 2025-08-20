#include "stdafx.h"
#include "BackGround.h"

BackGround::BackGround()
{
	m_modelRender.Init("Assets/modelData/gr02.tkm");

	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(),

		m_modelRender.GetModel().GetWorldMatrix());
	//“–‚½‚è”»’è‚ğ‰Â‹‰»‚·‚éB
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
}

BackGround::~BackGround()
{

}

void BackGround::Render(RenderContext& rc)
{
	//ƒ‚ƒfƒ‹‚ğ•`‰æ‚·‚éB
	m_modelRender.Draw(rc);
}