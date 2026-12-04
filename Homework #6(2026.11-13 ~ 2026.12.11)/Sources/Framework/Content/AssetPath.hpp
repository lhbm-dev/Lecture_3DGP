/**
 * @file
 * @brief 모델과 머티리얼에 저장된 참조 경로를 에셋 루트 안에서 해석합니다.
 */

#pragma once

#include <expected>
#include <filesystem>
#include <string>

namespace TUK
{
	/**
	 * @brief 파일 경로의 상위 디렉터리에서 지정한 분류를 찾아 그 부모를 루트로 반환합니다.
	 * @param[in] assetPath 에셋 파일 경로
	 * @param[in] category Models나 Materials처럼 탐색할 분류 디렉터리 이름
	 * @return 루트 경로 또는 분류를 찾지 못한 이유
	 */
	[[nodiscard]] inline std::expected<std::filesystem::path, std::string> FindAssetRootByCategory(
		const std::filesystem::path& assetPath,
		const std::filesystem::path& category);
	/**
	 * @brief 저장된 상대 참조를 해석하고 에셋 루트 바깥을 가리키는 경로를 거부합니다.
	 * @param[in] root 에셋 루트 디렉터리
	 * @param[in] relativePath 파일에 저장된 UTF-8 상대 경로
	 * @return 정규화된 경로 또는 유효하지 않은 참조에 대한 오류
	 */
	[[nodiscard]] inline std::expected<std::filesystem::path, std::string> ResolveAssetPath(
		const std::filesystem::path& root,
		const std::string&           relativePath);

	inline std::expected<std::filesystem::path, std::string> FindAssetRootByCategory(
		const std::filesystem::path& assetPath,
		const std::filesystem::path& category)
	{
		for (auto directory = assetPath.parent_path(); !directory.empty(); directory = directory.parent_path())
		{
			if (directory.filename() == category)
			{
				return directory.parent_path();
			}
			if (directory == directory.parent_path())
			{
				break;
			}
		}
		return std::unexpected("리소스 분류 디렉터리를 찾을 수 없습니다: " + assetPath.generic_string());
	}

	inline std::expected<std::filesystem::path, std::string> ResolveAssetPath(
		const std::filesystem::path& root,
		const std::string&           relativePath)
	{
		if (relativePath.empty() || relativePath.find('\0') != std::string::npos)
		{
			return std::unexpected("리소스 참조 경로가 비어 있거나 유효하지 않습니다.");
		}
		auto path = std::filesystem::path(std::u8string(relativePath.begin(), relativePath.end())).lexically_normal();
		if (root.filename() == "Content" && !path.empty() &&
			(*path.begin() == "Content" || *path.begin() == "Resources"))
		{
			path = path.lexically_relative(*path.begin());
		}
		if (path.empty() || path.has_root_path() || *path.begin() == "..")
		{
			return std::unexpected("리소스 참조 경로는 루트 디렉터리 내부여야 합니다: " + relativePath);
		}
		return (root / path).lexically_normal();
	}
}
