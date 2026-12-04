#pragma once

#include "../Core/Common.hpp"

#include "GPUBuffer.hpp"

namespace TUK
{
	/**
	 * @struct GPUMeshCreateInfo
	 * @brief 메시의 GPU 버퍼와 정점 간격, 인덱스 형식 및 토폴로지를 정의합니다.
	 */
	struct GPUMeshCreateInfo final
	{
		GPUBuffer                vertexBuffer;
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};
		GPUBuffer                indexBuffer;
		D3D12_INDEX_BUFFER_VIEW  indexBufferView{};
		D3D12_PRIMITIVE_TOPOLOGY primitive = D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;
	};

	/**
	 * @class GPUMesh
	 * @brief 그리기에서 재사용하는 정점·인덱스 버퍼와 토폴로지를 보관합니다.
	 */
	class GPUMesh
	{
	public:
		explicit GPUMesh(GPUMeshCreateInfo&& createInfo) noexcept;

		GPUMesh(const GPUMesh&) = delete;
		GPUMesh& operator=(const GPUMesh&) = delete;

		GPUMesh(GPUMesh&&) noexcept = default;
		GPUMesh& operator=(GPUMesh&&) noexcept = default;

		[[nodiscard]] const GPUBuffer&         GetVertexBuffer() const noexcept;
		[[nodiscard]] u32                      GetVertexCount() const noexcept;
		[[nodiscard]] D3D12_VERTEX_BUFFER_VIEW GetD3DVertexBufferView() const noexcept;

		[[nodiscard]] const GPUBuffer&        GetIndexBuffer() const noexcept;
		[[nodiscard]] u32                     GetIndexCount() const noexcept;
		[[nodiscard]] D3D12_INDEX_BUFFER_VIEW GetD3DIndexBufferView() const noexcept;

		[[nodiscard]] D3D12_PRIMITIVE_TOPOLOGY GetD3DTopology() const noexcept;

	private:
		GPUBuffer                vertexBuffer;
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView;

		GPUBuffer               indexBuffer;
		D3D12_INDEX_BUFFER_VIEW indexBufferView;

		D3D12_PRIMITIVE_TOPOLOGY primitive;
	};

	inline GPUMesh::GPUMesh(GPUMeshCreateInfo&& createInfo) noexcept
		: vertexBuffer(std::move(createInfo.vertexBuffer))
		, vertexBufferView(createInfo.vertexBufferView)
		, indexBuffer(std::move(createInfo.indexBuffer))
		, indexBufferView(createInfo.indexBufferView)
		, primitive(createInfo.primitive)
	{
	}
}
