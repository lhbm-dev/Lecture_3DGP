#include "Precompiled.hpp"

#include "Engine.hpp"
#include "App.hpp"
#include "Memory.hpp"

/** @brief 기본 메모리 풀 크기인 8MB를 나타냅니다. */
std::size_t frameBufferSize = 8 * 1024 * 1024;

/** @brief 기본 메모리 풀 크기인 32MB를 나타냅니다. */
std::size_t persistentBufferSize = 32 * 1024 * 1024;

/** @brief 프로세스 종료 코드를 저장합니다. */
INT exitCode = 0;

using namespace TUK::Framework;

INT APIENTRY
wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPTSTR lpCmdLine, _In_ INT nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(nCmdShow);
	UNREFERENCED_PARAMETER(hInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	const int       argc = __argc;
	wchar_t** const argv = __wargv;

	if (argc >= 3)
	{
		persistentBufferSize = std::stoull(argv[1]);
		frameBufferSize = std::stoull(argv[2]);
	}

	Memory::Initialize(persistentBufferSize, frameBufferSize);
	{
		std::unique_ptr<Engine> engine(CreateEngineInstance());
		std::unique_ptr<App>    app(CreateAppInstance());

		exitCode = engine->Run(*app);
	}
	Memory::Release();

	return exitCode;
}
