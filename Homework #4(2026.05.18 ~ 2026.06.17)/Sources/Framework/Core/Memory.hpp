#pragma once

#include <cstddef>
#include <memory_resource>
#include <utility>

namespace TUK::Framework
{
	using MemoryResource = std::pmr::memory_resource*;

	namespace Memory
	{
		/** @brief 메모리 풀을 할당합니다. */
		void Initialize(std::size_t persistentBufferSize, std::size_t frameBufferSize);

		/** @brief 메모리 풀을 해제합니다. */
		void Release();

		/** @brief 영구 보관에 사용하는 메모리 리소스를 반환합니다. */
		[[nodiscard]] MemoryResource GetPersistentResource() noexcept;

		/** @brief 영구 메모리 풀에서 객체 하나를 생성합니다. */
		template <class T, class... TArgs>
		[[nodiscard]] T* Allocate(TArgs&&... args)
		{
			std::pmr::polymorphic_allocator<T> alloc(GetPersistentResource());
			return alloc.new_object<T>(std::forward<TArgs>(args)...);
		}

		/** @brief 영구 메모리 풀의 객체 하나를 해제합니다. */
		template <class T>
		void Deallocate(T* ptr)
		{
			if (ptr)
			{
				std::pmr::polymorphic_allocator<T> alloc(GetPersistentResource());
				alloc.delete_object(ptr);
			}
		}
	}
}
