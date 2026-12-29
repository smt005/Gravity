// ◦ Xyz ◦
#pragma once

#include <GuiWindow/GuiWindow.h>

namespace AiWindows
{
	class MainWindow final : public Engine::GuiWindow
	{
	public:
		MainWindow(std::string_view name);
		virtual ~MainWindow() = default;

		void Render() override;
		void OnOpen() override;
	};
}
