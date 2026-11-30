#pragma once

#include "../Core/Common.hpp"

#include "ContentImporter.hpp"
#include "ModelContent.hpp"

namespace TUK
{
	class ModelContentImporter final : public ContentImporter<ModelContent>
	{
	public:
		using ContentImporter<ModelContent>::ContentImporter;

		[[nodiscard]] std::expected<std::unique_ptr<ModelContent>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}
