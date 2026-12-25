#include "StaticTexture.h"

#include<DirectXTex.h>
#pragma comment(lib, "DirectXTex.lib")

using namespace DirectX::ClassObject;

StaticTexture::StaticTexture() = default;
StaticTexture::~StaticTexture() = default;

HRESULT StaticTexture::create_texture(
	ID3D12Device* device_, 
	ID3D12GraphicsCommandList* list_, 
	Helper::DescriptorHeapHandles handles, 
	Microsoft::WRL::ComPtr<ID3D12Resource>& upload_resource, 
	const std::wstring& path
)
{
	auto image = Helper::TextureLoadHelper::load_texture(path);
	if (!image.has_value())
	{
		return E_INVALIDARG;
	}

	handles_ = handles;

	desc::StaticResourceDesc desc{};
	image_ = std::make_unique<Helper::TextureLoadHelper::ScratchImage>(std::move(image.value()));

	desc.resource_desc = Helper::TextureLoadHelper::create_texture2D_desc(
		image.value()
	);

	format_ = desc.resource_desc.Format;
	mip_levels = desc.resource_desc.MipLevels;

	desc.buffer_ = Helper::TextureLoadHelper::prepare_upload(
		device_,
		image.value()
	);

	desc.final_state = D3D12_RESOURCE_STATE_GENERIC_READ;

	return create_static_resource(device_, list_, upload_resource, desc);
}

HRESULT StaticTexture::create_resource_object(
	ID3D12Device* device_
)
{

	D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};

	srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;

	srvDesc.Format = format_;

	srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;

	srvDesc.Texture2D.MostDetailedMip = 0;
	srvDesc.Texture2D.MipLevels = mip_levels;

	device_->CreateShaderResourceView(
		resource_.Get(),
		&srvDesc,
		handles_.cpu_handle
	);

	return S_OK;
}
