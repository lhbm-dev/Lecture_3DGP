/**
 * @file
 * @brief 정점 버퍼와 인덱스 버퍼에 대응하는 D3D12 뷰 구성을 구현합니다.
 */

#include "Precompiled.hpp"
#include "GPUMesh.hpp"

namespace TUK
{
	const GPUBuffer& GPUMesh::GetVertexBuffer() const noexcept
	{
		return vertexBuffer;
	}

	u32 GPUMesh::GetVertexCount() const noexcept
	{
		return static_cast<u32>(vertexBufferView.SizeInBytes / vertexBufferView.StrideInBytes);
	}

	D3D12_VERTEX_BUFFER_VIEW GPUMesh::GetD3DVertexBufferView() const noexcept
	{
		return vertexBufferView;
	}

	const GPUBuffer& GPUMesh::GetIndexBuffer() const noexcept
	{
		return indexBuffer;
	}

	u32 GPUMesh::GetIndexCount() const noexcept
	{
		const u32 indexSize = indexBufferView.Format == DXGI_FORMAT_R16_UINT ? 2 : 4;
		return static_cast<u32>(indexBufferView.SizeInBytes / indexSize);
	}

	D3D12_INDEX_BUFFER_VIEW GPUMesh::GetD3DIndexBufferView() const noexcept
	{
		return indexBufferView;
	}

	D3D12_PRIMITIVE_TOPOLOGY GPUMesh::GetD3DTopology() const noexcept
	{
		return primitive;
	}
}
