#pragma once

#include "../Core/Common.hpp"

#include "ContentImporter.hpp"
#include "ShaderContent.hpp"

namespace TUK
{
	class GPUDevice;

	class ShaderContentImporter final : public ContentImporter<ShaderContent>
	{
	public:
		using ContentImporter<ShaderContent>::ContentImporter;

		[[nodiscard]] std::expected<std::unique_ptr<ShaderContent>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}
