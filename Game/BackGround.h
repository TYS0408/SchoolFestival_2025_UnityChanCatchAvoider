#pragma once
//背景。
class BackGround : public IGameObject
{
public:

    BackGround();
    ~BackGround();
   


    //描画関数。

    void Render(RenderContext& rc);
    PhysicsStaticObject physicsStaticObject;
    //モデルレンダ―。        
    ModelRender m_modelRender;
    //Vector3 m_scale = Vector3(5.0f, 5.0f, 5.0f);//背景の大きさ
    

};


