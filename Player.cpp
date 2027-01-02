#include "Player.h"
#include "Engine/Input.h"
#include "Engine/Model.h"
#include "Engine/Camera.h"
#include "Arrow.h"
#include "Ground.h"
#include <DirectXMath.h>
#include "Engine/Debug.h"

using namespace DirectX;

namespace
{
	//定数
	const XMFLOAT3 PlayerStartPos = XMFLOAT3(0.0f, 0.0f, 0.0f);
	const float PlayerHeight = 8.0f;//プレイヤーの視点の高さ

	const float WINDOW_WIDTH = 1280.0f;
	const float WINDOW_HEIGHT = 720.0f;

	const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル
	const float MoveSpeed = 0.5f; // 移動速度の調整

	const int MapWidth = 90;
	const int MapDepth = 90;
	

	//変数
	bool oldLaltPush_ = false; // 前回の左Altキーの押下状態

	XMFLOAT3 move;//XMFLOAT3に戻す用
	Arrow* arrow_ = nullptr; // 矢のインスタンスへのポインタ
}

Player::Player(GameObject* pParent) :
	GameObject(pParent, "Player"), hModel_(-1)
{
}


Player::~Player()
{}

void Player::Initialize()
{
	transform_.position_ = PlayerStartPos;

	//カメラの初期化
	Camera::SetPosition(XMFLOAT3(transform_.position_.x, transform_.position_.y + PlayerHeight, transform_.position_.z));//カメラの位置をプレイヤーの位置に合わせる
	Camera::SetTarget(XMFLOAT3(transform_.position_.x, transform_.position_.y + PlayerHeight, transform_.position_.z + 1.0f));//カメラの注視点をプレイヤーの前方に合わせる
	ShowCursor(false);//カーソルを非表示にする)
}

void Player::Update()
{

	camPos = XMFLOAT3(transform_.position_.x, transform_.position_.y + PlayerHeight, transform_.position_.z);
	playerPos = XMFLOAT3(transform_.position_.x, transform_.position_.y, transform_.position_.z);
	vPos = XMLoadFloat3(&playerPos);//XMVECTORへの読み込み
	vCamPos = XMLoadFloat3(&camPos);//XMVECTORへの読み込み
	matCamRot = XMMatrixRotationRollPitchYaw(XMConvertToRadians(transform_.rotate_.x), XMConvertToRadians(transform_.rotate_.y), 0.0f);
	vMove = XMVector3TransformCoord(vFront, matCamRot);

	XMStoreFloat3(&move, vMove);//XMFLOAT3に戻す

	XMStoreFloat3(&camTarget, vCamPos + vMove);

	Player::RotateByMouse();
	//移動処理
	if (Input::IsKey(DIK_W))
	{
		vPos = vPos + MoveSpeed * vMove;
		XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
	}
	if (Input::IsKey(DIK_S))
	{
		vPos = vPos - MoveSpeed * vMove;
		XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
	}
	if (Input::IsKey(DIK_A))
	{
		matCamRot = XMMatrixRotationRollPitchYaw(0.0f, XMConvertToRadians(transform_.rotate_.y + 90.0f), 0.0f);
		vMove = XMVector3TransformCoord(vFront, matCamRot);
		vPos = vPos - MoveSpeed * vMove;
		XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
	}
	if (Input::IsKey(DIK_D))
	{
		matCamRot = XMMatrixRotationRollPitchYaw(0.0f, XMConvertToRadians(transform_.rotate_.y - 90.0f), 0.0f);
		vMove = XMVector3TransformCoord(vFront, matCamRot);
		vPos = vPos - MoveSpeed * vMove;
		XMStoreFloat3(&transform_.position_, vPos);//ストア：書き込み
	}

	//if (transform_.position_.x > MapWidth) transform_.position_.x = MapWidth;
	//if (transform_.position_.x < -MapWidth) transform_.position_.x = -MapWidth;
	//if (transform_.position_.z > MapDepth) transform_.position_.z = MapDepth;
	//if (transform_.position_.z < -MapDepth) transform_.position_.z = -MapDepth;
	//
	//地面との当たり判定
	//レイキャストして、浮いてたら、地面まで落とす
	RayCastData data;
	data.start = transform_.position_;
	data.start.y = data.start.y + 1.0f;//自分の足元より高い位置から
	data.dir = { 0, -1, 0 }; //真下にレイを飛ばす

	Ground* pGround = (Ground*)FindObject("Ground");//groundオブジェクトを探す

	int hGroundModel = pGround->GetModelHandle();//groundオブジェクトのモデルのハンドルを得る
	Model::RayCast(hGroundModel, &data);//

	if (data.hit == true)
	{
		transform_.position_.y = transform_.position_.y + (1.0f - data.dist);
		//レイの発射位置から、地面までの距離を引く
	}


	if (Input::IsKeyDown(DIK_SPACE))
	{
		//弾を生成する
		Arrow* pArrow = Instantiate<Arrow>(GetParent()->GetParent());//親の親にして弾を出す
		pArrow->SetMoveVector(move);
		Transform arrowTransform;
		arrowTransform.position_ = { transform_.position_.x, transform_.position_.y + PlayerHeight, transform_.position_.z };
		arrowTransform.rotate_ = transform_.rotate_;
		pArrow->SetPosition(arrowTransform.position_);
		pArrow->SetRotate(arrowTransform.rotate_);
	}
	
}

void Player::Draw()
{
	if (arrow_ != nullptr)
	{
		arrow_->Draw();
	}
}

void Player::Release()
{}

void Player::RotateByMouse()
{
	Camera::SetPosition(XMFLOAT3(transform_.position_.x, transform_.position_.y + PlayerHeight, transform_.position_.z));//カメラの位置をプレイヤーの位置に合わせる
	float CenterX = WINDOW_WIDTH / 2.0f;
	float CenterY = WINDOW_HEIGHT / 2.0f;
	
	bool laltPush = Input::IsKey(DIK_LALT);
	
	//切り替えの瞬間だけtrueとfalseが入れ替わるようにする
	//マウスカーソルを表示
	if (laltPush && !oldLaltPush_)
	{
		ShowCursor(true);
	}
	// マウスカーソルを非表示
	if (!laltPush && oldLaltPush_)
	{
		ShowCursor(FALSE);
	}
	oldLaltPush_ = laltPush;

	
	//ALTキーが押されていない場合、視点移動とマウスカーソルを画面中央に戻処理を行う
	if (!laltPush)
	{
		float mouseX = Input::GetMousePosition().x;
		float mouseY = Input::GetMousePosition().y;
		//マウスが動いた場合、カメラの注視点を更新
		if (mouseX != CenterX || mouseY != CenterY)
		{
			//マウスの移動量を計算
			float rotX = (mouseX - CenterX) * 0.1f;
			float rotY = (mouseY - CenterY) * 0.1f;
			transform_.rotate_.y += rotX;
			transform_.rotate_.x += rotY;
		}
		

		Camera::SetTarget(camTarget);
		//マウスカーソルを画面中央に戻す
		POINT mousePos = { (LONG)CenterX, (LONG)CenterY };
		ClientToScreen(GetActiveWindow(), &mousePos);
		SetCursorPos(mousePos.x, mousePos.y);
	}
	
	


}
