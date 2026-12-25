#include "TextureLoadHelper.h"

#include<DirectXTex.h>
#pragma comment(lib, "DirectXTex.lib")

#include <filesystem>
#include<algorithm>
#include"GPUResourceDescHelper.h"

using namespace DirectX::Helper;

std::optional<DirectX::ScratchImage> TextureLoadHelper::load_texture(
    const std::wstring& path
)
{
    auto ext = std::filesystem::path(path).extension().wstring();

    std::transform(
        ext.begin(),
        ext.end(),
        ext.begin(),
        ::towlower
    );

    ScratchImage image{};
    HRESULT hr{};

    if (ext == L".dds")
    {
        hr = DirectX::LoadFromDDSFile(
            path.c_str(),
            DirectX::DDS_FLAGS_NONE,
            nullptr,
            image
        );
    }
    else if (ext == L".tga")
    {
        hr = DirectX::LoadFromTGAFile(
            path.c_str(),
            DirectX::TGA_FLAGS_NONE,
            nullptr,
            image
        );
    }
    else if (ext == L".hdr")
    {
        hr = DirectX::LoadFromHDRFile(
            path.c_str(),
            nullptr,
            image
        );
    }
    else
    {
        hr = DirectX::LoadFromWICFile(
            path.c_str(),
            DirectX::WIC_FLAGS_NONE,
            nullptr,
            image
        );
    }

    if (FAILED(hr))
    {
        return std::nullopt;
    }

    return image;
}

D3D12_RESOURCE_DESC TextureLoadHelper::create_texture2D_desc(
    const ScratchImage& image
)
{

    const auto& meta = image.GetMetadata();

    return GPUResourceDescHelper::get_tex2D_desc(
        meta.format,
        meta.width,
        meta.height,
        meta.arraySize,
        meta.mipLevels
    );
}

std::vector<D3D12_SUBRESOURCE_DATA> TextureLoadHelper::prepare_upload(
    ID3D12Device* device_,
    const ScratchImage& image
)
{
    std::vector<D3D12_SUBRESOURCE_DATA> subresources;

    const auto hr = PrepareUpload(
        device_,
        image.GetImages(),
        image.GetImageCount(),
        image.GetMetadata(),
        subresources
    );

    if (FAILED(hr))
    {
        return {};
    }

    return subresources;
}
