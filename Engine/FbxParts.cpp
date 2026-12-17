#include "FbxParts.h"
#include "Fbx.h"
#include "Global.h"
#include "Direct3D.h"
#include "Camera.h"

//コンストラクタ
FbxParts::FbxParts():
	ppIndexBuffer_(nullptr), pMaterial_(nullptr), 
	pVertexBuffer_(nullptr), pConstantBuffer_(nullptr),
	pVertexData_(nullptr), ppIndexData_(nullptr)
{
}

//デストラクタ
FbxParts::~FbxParts()
{
	SAFE_DELETE_ARRAY(pBoneArray_);
	SAFE_DELETE_ARRAY(ppCluster_);

	if (pWeightArray_ != nullptr)
	{
		for (DWORD i = 0; i < vertexCount_; i++)
		{
			SAFE_DELETE_ARRAY(pWeightArray_[i].pBoneIndex);
			SAFE_DELETE_ARRAY(pWeightArray_[i].pBoneWeight);
		}
		SAFE_DELETE_ARRAY(pWeightArray_);
	}



	SAFE_DELETE_ARRAY(pVertexData_);
	for (DWORD i = 0; i < materialCount_; i++)
	{
		SAFE_RELEASE(ppIndexBuffer_[i]);
		SAFE_DELETE(ppIndexData_[i]);
		SAFE_DELETE(pMaterial_[i].pTexture);

	}
	SAFE_DELETE_ARRAY(ppIndexBuffer_);
	SAFE_DELETE_ARRAY(ppIndexData_);
	SAFE_DELETE_ARRAY(pMaterial_);

	SAFE_RELEASE(pVertexBuffer_);
	SAFE_RELEASE(pConstantBuffer_);
}

//FBXファイルから情報をロードして諸々準備する
HRESULT FbxParts::Init(FbxNode *pNode)
{
	meshNode_ = pNode;
	//ノードからメッシュの情報を取得
	FbxMesh* mesh = pNode->GetMesh();

	//各情報の個数を取得
	vertexCount_ = mesh->GetControlPointsCount();			//頂点の数
	polygonCount_ = mesh->GetPolygonCount();				//ポリゴンの数
	polygonVertexCount_ = mesh->GetPolygonVertexCount();	//ポリゴン頂点インデックス数 


	InitVertex(mesh);		//頂点バッファ準備
	InitMaterial(pNode);	//マテリアル準備
	InitIndex(mesh);		//インデックスバッファ準備
	InitSkelton(mesh);		//骨の情報を準備
	IntConstantBuffer();	//コンスタントバッファ（シェーダーに情報を送るやつ）準備

	return E_NOTIMPL;
}


//頂点バッファ準備
void FbxParts::InitVertex(fbxsdk::FbxMesh * mesh)
{
	if (mesh->GetLayer(0) == nullptr) return;
	pVertexData_ = new VERTEX[vertexCount_];

	for (DWORD poly = 0; poly < polygonCount_; poly++)
	{
		//3頂点分
		for (int vertex = 0; vertex < 3; vertex++)
		{
			int index = mesh->GetPolygonVertex(poly, vertex);

			/////////////////////////頂点の位置/////////////////////////////////////
			FbxVector4 pos = mesh->GetControlPointAt(index);
			pVertexData_[index].position = XMFLOAT3((float)pos[0], (float)pos[1], (float)pos[2]);

			/////////////////////////頂点の法線/////////////////////////////////////
			FbxVector4 Normal;
			mesh->GetPolygonVertexNormal(poly, vertex, Normal);	//ｉ番目のポリゴンの、ｊ番目の頂点の法線をゲット
			pVertexData_[index].normal = XMFLOAT3((float)Normal[0], (float)Normal[1], (float)Normal[2]);

			///////////////////////////頂点のＵＶ/////////////////////////////////////
			FbxLayerElementUV * pUV = mesh->GetLayer(0)->GetUVs();
			int uvIndex = mesh->GetTextureUVIndex(poly, vertex, FbxLayerElement::eTextureDiffuse);
			if (pUV != nullptr)
			{ 
				FbxVector2 uv = pUV->GetDirectArray().GetAt(uvIndex);
				pVertexData_[index].uv = XMFLOAT3((float)uv.mData[0], (float)(1.0f - uv.mData[1]), 0.0f);
			}
		}
	}


	///////////////////////////頂点のＵＶ/////////////////////////////////////
	int m_dwNumUV = mesh->GetTextureUVCount();
	FbxLayerElementUV * pUV = mesh->GetLayer(0)->GetUVs();
	if (m_dwNumUV > 0 && pUV->GetMappingMode() == FbxLayerElement::eByControlPoint)
	{
		for (int k = 0; k < m_dwNumUV; k++)
		{
			FbxVector2 uv = pUV->GetDirectArray().GetAt(k);
			pVertexData_[k].uv = XMFLOAT3((float)uv.mData[0], (float)(1.0f - uv.mData[1]), 0.0f);
		}
	}


	// 頂点データ用バッファの設定
	D3D11_BUFFER_DESC bd_vertex;
	bd_vertex.ByteWidth = sizeof(VERTEX) * mesh->GetControlPointsCount();
	bd_vertex.Usage = D3D11_USAGE_DYNAMIC;
	bd_vertex.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd_vertex.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	bd_vertex.MiscFlags = 0;
	bd_vertex.StructureByteStride = 0;
	D3D11_SUBRESOURCE_DATA data_vertex;
	data_vertex.pSysMem = pVertexData_;
	Direct3D::pDevice_->CreateBuffer(&bd_vertex, &data_vertex, &pVertexBuffer_);


}

//マテリアル準備
void FbxParts::InitMaterial(fbxsdk::FbxNode * pNode)
{

	// マテリアルバッファの生成
	materialCount_ = pNode->GetMaterialCount();
	pMaterial_ = new MATERIAL[materialCount_];



	for (DWORD i = 0; i < materialCount_; i++)
	{
		ZeroMemory(&pMaterial_[i], sizeof(pMaterial_[i]));

		// フォンシェーディングを想定したマテリアルバッファの抽出
		FbxSurfaceMaterial* pMaterial = pNode->GetMaterial(i);
		FbxSurfacePhong* pPhong = (FbxSurfacePhong*)pMaterial;

		// 環境光＆拡散反射光＆鏡面反射光の反射成分値を取得
		FbxDouble3  ambient = FbxDouble3(0, 0, 0);
		FbxDouble3  diffuse = FbxDouble3(0, 0, 0);
		FbxDouble3  specular = FbxDouble3(0, 0, 0);
		ambient = pPhong->Ambient;
		diffuse = pPhong->Diffuse;



		// 環境光＆拡散反射光＆鏡面反射光の反射成分値をマテリアルバッファにコピー
		pMaterial_[i].ambient = XMFLOAT4((float)ambient[0], (float)ambient[1], (float)ambient[2], 1.0f);
		pMaterial_[i].diffuse = XMFLOAT4((float)diffuse[0], (float)diffuse[1], (float)diffuse[2], 1.0f);
		pMaterial_[i].specular = XMFLOAT4(0, 0, 0, 0);
		pMaterial_[i].shininess = 0;


		if (pMaterial->GetClassId().Is(FbxSurfacePhong::ClassId))
		{
			specular = pPhong->Specular;
			pMaterial_[i].specular = XMFLOAT4((float)specular[0], (float)specular[1], (float)specular[2], 1.0f);
			pMaterial_[i].shininess = (float)pPhong->Shininess;
		}


		InitTexture(pMaterial, i);

	}

}

//テクスチャ準備
void FbxParts::InitTexture(fbxsdk::FbxSurfaceMaterial * pMaterial, const DWORD &i)
{
	pMaterial_[i].pTexture = nullptr;


	// テクスチャー情報の取得
	FbxProperty  lProperty = pMaterial->FindProperty(FbxSurfaceMaterial::sDiffuse);

	//テクスチャの数
	int fileTextureCount = lProperty.GetSrcObjectCount<FbxFileTexture>();

	if (fileTextureCount > 0)
	{
		FbxFileTexture* texture = lProperty.GetSrcObject<FbxFileTexture>(0);

		//ファイル名+拡張だけにする
		char name[_MAX_FNAME];	//ファイル名
		char ext[_MAX_EXT];		//拡張子
		_splitpath_s(texture->GetRelativeFileName(), nullptr, 0, nullptr, 0, name, _MAX_FNAME, ext, _MAX_EXT);
		wsprintf(name, "%s%s", name, ext);



		pMaterial_[i].pTexture = new Texture;
		pMaterial_[i].pTexture->Load(name);


	}
}

//インデックスバッファ準備
void FbxParts::InitIndex(fbxsdk::FbxMesh * mesh)
{
	// マテリアルの数だけインデックスバッファーを作成
	ppIndexBuffer_ = new ID3D11Buffer*[materialCount_];
	ppIndexData_ = new DWORD*[materialCount_];

	

	int count = 0;

	// マテリアルから「ポリゴン平面」の情報を抽出する
	for (DWORD i = 0; i < materialCount_; i++)
	{
		count = 0;
		DWORD *pIndex = new DWORD[polygonCount_ * 3];
		ZeroMemory(&pIndex[i], sizeof(pIndex[i]));

		// ポリゴンを構成する三角形平面が、
		// 「頂点バッファ」内のどの頂点を利用しているかを調べる
		for (DWORD j = 0; j < polygonCount_; j++)
		{
			FbxLayerElementMaterial *   mtl = mesh->GetLayer(0)->GetMaterials();
			int mtlId = mtl->GetIndexArray().GetAt(j);
			if (mtlId == i)
			{
				for (DWORD k = 0; k < 3; k++)
				{
					pIndex[count + k] = mesh->GetPolygonVertex(j, k);
				}
				count += 3;
			}
		}

		// インデックスバッファを生成する
		D3D11_BUFFER_DESC   bd;
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(int) * count;
		bd.BindFlags = D3D10_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		bd.MiscFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		InitData.pSysMem = pIndex;
		InitData.SysMemPitch = 0;
		InitData.SysMemSlicePitch = 0;
		if (FAILED(Direct3D::pDevice_->CreateBuffer(&bd, &InitData, &ppIndexBuffer_[i])))
		{
			//MessageBox(0, "インデックスバッファの生成に失敗", fbxFileName, MB_OK);
			//return FALSE;
		}
		pMaterial_[i].polygonCount = count / 3;
		ppIndexData_[i] = new DWORD[count];
		memcpy(ppIndexData_[i], pIndex, sizeof(DWORD) * count);
		SAFE_DELETE_ARRAY(pIndex);
	}

}

//骨の情報を準備
void FbxParts::InitSkelton(FbxMesh * pMesh)
{
	//スキン型のデフォーマだけを取得する
	pSkinInfo_ = static_cast<FbxSkin*>(
		pMesh->GetDeformer(0, FbxDeformer::eSkin));

	//スキンがない場合は終了する
	if (pSkinInfo_ == nullptr)
	{
		return;
	}

	// 頂点からポリゴンを逆引きするための情報を作成する
	struct  POLY_INDEX
	{
		int *   polyIndex;      // ポリゴンの番号
		int *   vertexIndex;    // 頂点の番号
		int     numRef;         // 頂点を共有するポリゴンの数
	};

	POLY_INDEX * polyTable = new POLY_INDEX[vertexCount_];
	for (DWORD i = 0; i < vertexCount_; i++)
	{
		// 三角形ポリゴンに合わせて、頂点とポリゴンの関連情報を構築する
		// 総頂点数＝ポリゴン数×３頂点
		polyTable[i].polyIndex = new int[polygonCount_ * 3];
		polyTable[i].vertexIndex = new int[polygonCount_ * 3];
		polyTable[i].numRef = 0;
		ZeroMemory(polyTable[i].polyIndex, sizeof(int)* polygonCount_ * 3);
		ZeroMemory(polyTable[i].vertexIndex, sizeof(int)* polygonCount_ * 3);

		// ポリゴン間で共有する頂点を列挙する
		for (DWORD k = 0; k < polygonCount_; k++)
		{
			for (int m = 0; m < 3; m++)
			{
				if (pMesh->GetPolygonVertex(k, m) == i)
				{
					polyTable[i].polyIndex[polyTable[i].numRef] = k;
					polyTable[i].vertexIndex[polyTable[i].numRef] = m;
					polyTable[i].numRef++;
				}
			}
		}
	}

	// ボーン情報を取得する
	numBone_ = pSkinInfo_->GetClusterCount();
	ppCluster_ = new FbxCluster*[numBone_];
	for (int i = 0; i < numBone_; i++)
	{
		ppCluster_[i] = pSkinInfo_->GetCluster(i);
	}

	// ボーンの数に合わせてウェイト情報を準備する
	pWeightArray_ = new FbxParts::Weight[vertexCount_];
	for (DWORD i = 0; i < vertexCount_; i++)
	{
		pWeightArray_[i].posOrigin = pVertexData_[i].position;
		pWeightArray_[i].normalOrigin = pVertexData_[i].normal;
		pWeightArray_[i].pBoneIndex = new int[numBone_];
		pWeightArray_[i].pBoneWeight = new float[numBone_];
		for (int j = 0; j < numBone_; j++)
		{
			pWeightArray_[i].pBoneIndex[j] = -1;
			pWeightArray_[i].pBoneWeight[j] = 0.0f;
		}
	}




	// それぞれのボーンに影響を受ける頂点を調べる
	// そこから逆に、頂点ベースでボーンインデックス・重みを整頓する
	for (int i = 0; i < numBone_; i++)
	{
		int numIndex = ppCluster_[i]->GetControlPointIndicesCount();   //このボーンに影響を受ける頂点数
		int * piIndex = ppCluster_[i]->GetControlPointIndices();       //ボーン/ウェイト情報の番号
		double * pdWeight = ppCluster_[i]->GetControlPointWeights();     //頂点ごとのウェイト情報

																				 //頂点側からインデックスをたどって、頂点サイドで整理する
		for (int k = 0; k < numIndex; k++)
		{
			// 頂点に関連付けられたウェイト情報がボーン５本以上の場合は、重みの大きい順に４本に絞る
			for (int m = 0; m < 4; m++)
			{
				if (m >= numBone_)
					break;

				if (pdWeight[k] > pWeightArray_[piIndex[k]].pBoneWeight[m])
				{
					for (int n = numBone_ - 1; n > m; n--)
					{
						pWeightArray_[piIndex[k]].pBoneIndex[n] = pWeightArray_[piIndex[k]].pBoneIndex[n - 1];
						pWeightArray_[piIndex[k]].pBoneWeight[n] = pWeightArray_[piIndex[k]].pBoneWeight[n - 1];
					}
					pWeightArray_[piIndex[k]].pBoneIndex[m] = i;
					pWeightArray_[piIndex[k]].pBoneWeight[m] = (float)pdWeight[k];
					break;
				}
			}

		}
	}

	//ボーンを生成
	pBoneArray_ = new FbxParts::Bone[numBone_];
	for (int i = 0; i < numBone_; i++)
	{
		// ボーンのデフォルト位置を取得する
		FbxAMatrix  matrix;
		ppCluster_[i]->GetTransformLinkMatrix(matrix);

		// 行列コピー（Fbx形式からDirectXへの変換）
		XMFLOAT4X4 pose;
		for (DWORD x = 0; x < 4; x++)
		{
			for (DWORD y = 0; y < 4; y++)
			{
				pose(x,y) = (float)matrix.Get(x, y);
			}
		}
		pBoneArray_[i].bindPose = XMLoadFloat4x4(&pose);
	}

	// 一時的なメモリ領域を解放する
	for (DWORD i = 0; i < vertexCount_; i++)
	{
		SAFE_DELETE_ARRAY(polyTable[i].polyIndex);
		SAFE_DELETE_ARRAY(polyTable[i].vertexIndex);
	}
	SAFE_DELETE_ARRAY(polyTable);

}

//コンスタントバッファ（シェーダーに情報を送るやつ）準備
void FbxParts::IntConstantBuffer()
{
	// 定数バッファの作成(パラメータ受け渡し用)
	D3D11_BUFFER_DESC cb;
	cb.ByteWidth = sizeof(CONSTANT_BUFFER);
	cb.Usage = D3D11_USAGE_DYNAMIC;
	cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	cb.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	cb.MiscFlags = 0;
	cb.StructureByteStride = 0;
	Direct3D::pDevice_->CreateBuffer(&cb, NULL, &pConstantBuffer_);
}

//描画
void FbxParts::Draw(Transform& transform)
{
	//今から描画する頂点情報をシェーダに伝える
	UINT stride = sizeof(VERTEX);
	UINT offset = 0;
	Direct3D::pContext_->IASetVertexBuffers(0, 1, &pVertexBuffer_, &stride, &offset);

	//使用するコンスタントバッファをシェーダに伝える
	Direct3D::pContext_->VSSetConstantBuffers(0, 1, &pConstantBuffer_);
	Direct3D::pContext_->PSSetConstantBuffers(0, 1, &pConstantBuffer_);


	//シェーダーのコンスタントバッファーに各種データを渡す
	for (DWORD i = 0; i < materialCount_; i++)
	{
		// インデックスバッファーをセット
		UINT    stride = sizeof(int);
		UINT    offset = 0;
		Direct3D::pContext_->IASetIndexBuffer(ppIndexBuffer_[i], DXGI_FORMAT_R32_UINT, 0);


		// パラメータの受け渡し
		D3D11_MAPPED_SUBRESOURCE pdata;
		CONSTANT_BUFFER cb;
		cb.worldVewProj =	XMMatrixTranspose(transform.GetWorldMatrix() * Camera::GetViewMatrix() * Camera::GetProjectionMatrix());						// リソースへ送る値をセット
		cb.world =		XMMatrixTranspose(transform.GetWorldMatrix());
		cb.normalTrans =	XMMatrixTranspose(transform.matRotate_ * XMMatrixInverse(nullptr, transform.matScale_));
		//cb.ambient = pMaterial_[i].ambient;
		cb.ambient = XMFLOAT4{ 0.4f, 0.4f, 0.4f, 1.0f };
		cb.diffuse = pMaterial_[i].diffuse;
		cb.speculer = pMaterial_[i].specular;
		cb.shininess = pMaterial_[i].shininess;
		cb.cameraPosition = XMFLOAT4(Camera::GetPosition().x, Camera::GetPosition().y, Camera::GetPosition().z, 0);
		cb.lightDirection = XMFLOAT4(1, -1, 1, 0);
		cb.isTexture = pMaterial_[i].pTexture != nullptr;


		Direct3D::pContext_->Map(pConstantBuffer_, 0, D3D11_MAP_WRITE_DISCARD, 0, &pdata);	// GPUからのリソースアクセスを一時止める
		memcpy_s(pdata.pData, pdata.RowPitch, (void*)(&cb), sizeof(cb));		// リソースへ値を送る



		// テクスチャをシェーダーに設定

		if (cb.isTexture)
		{
			ID3D11SamplerState*			pSampler = pMaterial_[i].pTexture->GetSampler();
			Direct3D::pContext_->PSSetSamplers(0, 1, &pSampler);

			ID3D11ShaderResourceView*	pSRV = pMaterial_[i].pTexture->GetSRV();
			Direct3D::pContext_->PSSetShaderResources(0, 1, &pSRV);
		}
		Direct3D::pContext_->Unmap(pConstantBuffer_, 0);									// GPUからのリソースアクセスを再開

		 //ポリゴンメッシュを描画する
		Direct3D::pContext_->DrawIndexed(pMaterial_[i].polygonCount * 3, 0, 0);
	}

}

//ボーン有りのモデルを描画
void FbxParts::DrawSkinAnime(Transform& transform, FbxTime time)
{
	//スキンがない場合は通常描画する
	if (pSkinInfo_ == nullptr || meshNode_ == nullptr ||
		numBone_ == 0)
	{
		Draw(transform);
		return;
	}

	//この実装で扱うウェイト方式を取得する
	FbxCluster::ELinkMode linkMode =
		ppCluster_[0]->GetLinkMode();

	//加算方式は別の計算が必要なので、この実装では扱わない
	if (linkMode == FbxCluster::eAdditive)
	{
		return;
	}

	//メッシュ固有の幾何変換を作成する
	FbxAMatrix geometry;
	geometry.SetIdentity();
	geometry.SetT(meshNode_->GetGeometricTranslation(
		FbxNode::eSourcePivot));
	geometry.SetR(meshNode_->GetGeometricRotation(
		FbxNode::eSourcePivot));
	geometry.SetS(meshNode_->GetGeometricScaling(
		FbxNode::eSourcePivot));

	//現在のメッシュの変換を取得する
	FbxAMatrix meshCurrent =
		meshNode_->EvaluateGlobalTransform(time);

	//変形後の頂点位置を蓄積する領域を用意する
	std::vector<XMFLOAT3> positions(
		vertexCount_, XMFLOAT3(0.0f, 0.0f, 0.0f));

	//変形後の法線を蓄積する領域を用意する
	std::vector<XMFLOAT3> normals(
		vertexCount_, XMFLOAT3(0.0f, 0.0f, 0.0f));

	//各頂点のウェイト合計を用意する
	std::vector<double> weightSums(vertexCount_, 0.0);

	//各ボーンによる変形を計算する
	for (int bone = 0; bone < numBone_; bone++)
	{
		//対象のクラスタを取得する
		FbxCluster* cluster = ppCluster_[bone];

		//リンク先がないクラスタは除外する
		if (cluster == nullptr || cluster->GetLink() == nullptr)
		{
			continue;
		}

		//メッシュのバインド行列を取得する
		FbxAMatrix meshBind;
		cluster->GetTransformMatrix(meshBind);

		//ボーンのバインド行列を取得する
		FbxAMatrix boneBind;
		cluster->GetTransformLinkMatrix(boneBind);

		//現在のボーンの行列を取得する
		FbxAMatrix boneCurrent =
			cluster->GetLink()->EvaluateGlobalTransform(time);

		//元の頂点からFBXシーン座標へ変換する行列を作る
		FbxAMatrix skinMatrix =
			boneCurrent * boneBind.Inverse() *
			meshBind * geometry;

		//FBX行列をDirectXの行列に変換する
		XMFLOAT4X4 matrixData;
		for (int row = 0; row < 4; row++)
		{
			for (int column = 0; column < 4; column++)
			{
				matrixData(row, column) =
					static_cast<float>(
						skinMatrix.Get(row, column));
			}
		}

		//法線用に逆転置行列を作る
		XMMATRIX matrix = XMLoadFloat4x4(&matrixData);
		XMMATRIX normalMatrix = XMMatrixTranspose(
			XMMatrixInverse(nullptr, matrix));

		//クラスタが参照する頂点とウェイトを取得する
		int count = cluster->GetControlPointIndicesCount();
		int* indices = cluster->GetControlPointIndices();
		double* weights = cluster->GetControlPointWeights();

		//影響を受ける頂点へ変形結果を加算する
		for (int index = 0; index < count; index++)
		{
			//対象の頂点番号を取得する
			int vertex = indices[index];

			//範囲外の頂点番号は除外する
			if (vertex < 0 ||
				vertex >= static_cast<int>(vertexCount_))
			{
				continue;
			}

			//ウェイトを取得する
			float weight = static_cast<float>(weights[index]);

			//元の位置と法線を取得する
			XMVECTOR position = XMLoadFloat3(
				&pWeightArray_[vertex].posOrigin);
			XMVECTOR normal = XMLoadFloat3(
				&pWeightArray_[vertex].normalOrigin);

			//変形した位置にウェイトを掛ける
			position = XMVector3TransformCoord(
				position, matrix) * weight;

			//変形した法線にウェイトを掛ける
			normal = XMVector3TransformNormal(
				normal, normalMatrix) * weight;

			//位置の変形結果を加算する
			XMStoreFloat3(
				&positions[vertex],
				XMLoadFloat3(&positions[vertex]) + position);

			//法線の変形結果を加算する
			XMStoreFloat3(
				&normals[vertex],
				XMLoadFloat3(&normals[vertex]) + normal);

			//ウェイトの合計を加算する
			weightSums[vertex] += weights[index];
		}
	}

	//ウェイトなしの頂点に使うメッシュ変換を作る
	FbxAMatrix meshMatrix = meshCurrent * geometry;
	XMFLOAT4X4 meshData;
	for (int row = 0; row < 4; row++)
	{
		for (int column = 0; column < 4; column++)
		{
			meshData(row, column) =
				static_cast<float>(meshMatrix.Get(row, column));
		}
	}

	//メッシュの位置と法線の変換行列を作る
	XMMATRIX meshTransform = XMLoadFloat4x4(&meshData);
	XMMATRIX meshNormal = XMMatrixTranspose(
		XMMatrixInverse(nullptr, meshTransform));

	//各頂点の最終結果を設定する
	for (DWORD vertex = 0; vertex < vertexCount_; vertex++)
	{
		//スキニングの加算結果を取得する
		XMVECTOR position = XMLoadFloat3(&positions[vertex]);
		XMVECTOR normal = XMLoadFloat3(&normals[vertex]);

		//元の位置をFBXシーン座標へ変換する
		XMVECTOR originalPosition = XMVector3TransformCoord(
			XMLoadFloat3(&pWeightArray_[vertex].posOrigin),
			meshTransform);

		//元の法線をFBXシーン座標へ変換する
		XMVECTOR originalNormal = XMVector3TransformNormal(
			XMLoadFloat3(&pWeightArray_[vertex].normalOrigin),
			meshNormal);

		//ウェイトなしの頂点はメッシュの変換だけ適用する
		if (weightSums[vertex] <= 0.0)
		{
			position = originalPosition;
			normal = originalNormal;
		}
		//正規化方式ではウェイト合計で割る
		else if (linkMode == FbxCluster::eNormalize)
		{
			float total = static_cast<float>(weightSums[vertex]);
			position /= total;
			normal /= total;
		}
		//合計1方式では残りの影響を元の頂点で補う
		else if (linkMode == FbxCluster::eTotalOne)
		{
			float remaining =
				1.0f - static_cast<float>(weightSums[vertex]);
			position += originalPosition * remaining;
			normal += originalNormal * remaining;
		}

		//頂点位置を書き込む
		XMStoreFloat3(&pVertexData_[vertex].position, position);

		//法線を正規化して書き込む
		XMStoreFloat3(
			&pVertexData_[vertex].normal,
			XMVector3Normalize(normal));
	}

	//GPUの頂点バッファを更新する
	D3D11_MAPPED_SUBRESOURCE mapped{};
	HRESULT result = Direct3D::pContext_->Map(
		pVertexBuffer_, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);

	//バッファの更新に失敗した場合は終了する
	if (FAILED(result))
	{
		return;
	}

	//変形後の頂点データをコピーする
	memcpy(
		mapped.pData,
		pVertexData_,
		sizeof(VERTEX) * vertexCount_);

	//バッファの更新を終了する
	Direct3D::pContext_->Unmap(pVertexBuffer_, 0);

	//ゲーム側のTransformを使って描画する
	Draw(transform);
}

void FbxParts::DrawMeshAnime(Transform& transform, FbxTime time, FbxScene * scene)
{
	//// その瞬間の自分の姿勢行列を得る
	//FbxAnimEvaluator *evaluator = scene->GetAnimationEvaluator();
	//FbxMatrix mCurrentOrentation = evaluator->GetNodeGlobalTransform(_pNode, time);

	//// Fbx形式の行列からDirectX形式の行列へのコピー（4×4の行列）
	//for (DWORD x = 0; x < 4; x++)
	//{
	//	for (DWORD y = 0; y < 4; y++)
	//	{
	//		_localMatrix(x, y) = (float)mCurrentOrentation.Get(x, y);
	//	}
	//}

	Draw(transform);
}

bool FbxParts::GetBonePosition(std::string boneName, XMFLOAT3 * position)
{
	for (int i = 0; i < numBone_; i++)
	{
		if (boneName == ppCluster_[i]->GetLink()->GetName())
		{
			FbxAMatrix  matrix;
			ppCluster_[i]->GetTransformLinkMatrix(matrix);

			position->x = (float)matrix[3][0];
			position->y = (float)matrix[3][1];
			position->z = (float)matrix[3][2];

			return true;
		}

	}

	return false;
}

void FbxParts::RayCast(RayCastData * data)
{
	data->hit = FALSE;

	//マテリアル毎
	for (DWORD i = 0; i < materialCount_; i++)
	{
		//そのマテリアルのポリゴン毎
		for (DWORD j = 0; j < pMaterial_[i].polygonCount; j++)
		{
			//3頂点
			XMFLOAT3 ver[3];
			ver[0] = pVertexData_[ppIndexData_[i][j * 3 + 0]].position;
			ver[1] = pVertexData_[ppIndexData_[i][j * 3 + 1]].position;
			ver[2] = pVertexData_[ppIndexData_[i][j * 3 + 2]].position;

			BOOL  hit = FALSE;
			float dist = 0.0f;

			hit = Direct3D::Intersect(data->start, data->dir, ver[0], ver[1], ver[2], &dist);


			if (hit && dist < data->dist)
			{
				data->hit = TRUE;
				data->dist = dist;
			}
		}
	}
}
