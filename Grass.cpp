#include "Grass.h"
#include "Engine/Model.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"

Grass::Grass(GameObject* pParent)
	:GameObject(pParent, "Grass", ObjectType::Plant)
{
}

Grass::~Grass()
{
}

void Grass::Initialize()
{
	hModel_ = Model::Load("Grass.fbx");
	GrassHeight_ = 1.0f;

    transform_.position_ = XMFLOAT3{
        static_cast<float>(rand() % 100 - 50),
        5,
        static_cast<float>(rand() % 100 - 50)
    };
	transform_.scale_ = XMFLOAT3{ 3.0f, 3.0f, 3.0f };
	Collider* collider = new SphereCollider({ 0.0f, GrassHeight_, 0.0f }, 1.0f);
	AddCollider(collider);//コライダーに追加
}

void Grass::Update()
{
    SnapToGround(GrassHeight_);
}

void Grass::Draw()
{
    Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Grass::Release()
{
}

void Grass::OnCollision(GameObject* pTarget)
{
	//if (pTarget->GetObjectName() == "Rabbit")
	//{
	//	// 当たった時の処理
	//	KillMe();
	//}
}

void Grass::SnapToGround(float height)
{
    //地面との当たり判定
    //レイキャストして、浮いてたら、地面まで落とす
    RayCastData data;
    data.start = transform_.position_;
    data.start.y = data.start.y + height * 2;//自分の足元より高い位置から
    data.dir = { 0, -1, 0 }; //真下にレイを飛ばす

    Ground* ground = (Ground*)FindObject("Ground");//groundオブジェクトを探す

    int groundModelHandle = ground->GetModelHandle();//groundオブジェクトのモデルのハンドルを得る
    Model::RayCast(groundModelHandle, &data);//

    if (data.hit == true)
    {
        transform_.position_.y = transform_.position_.y + (height * 2 - data.dist);
        //レイの発射位置から、地面までの距離を引く
    }
}