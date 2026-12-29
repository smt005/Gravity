// ◦ Xyz ◦

#include "MainWindow.h"
#include <Screen.h>
#include <imgui.h>
#include <Logs.h>

namespace AiWindows
{
	MainWindow::MainWindow(std::string_view name)
		: Engine::GuiWindow(std::string(name))
	{
		SetFlags(ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);
	}
	
	void MainWindow::OnOpen()
	{
		using namespace Engine;

		const auto size = ImGui::GetWindowSize();
		const ImVec2 pos = { ScreenParams::Width() / 2.f - size.x, ScreenParams::Height() / 2.f - size.y };
		ImGui::SetWindowPos(pos);
	}

	void MainWindow::Render()
	{
		static size_t counter = 0;
		
		ImGui::Dummy(ImVec2(0.f, 10.f));
		ImGui::Text("Текст: %d", counter);

		ImGui::Dummy(ImVec2(0.f, 10.f));
		if (ImGui::Button("Start##start_btn", ImVec2(100.f, 20.f))) {
			++counter;
		}

		ImGui::Dummy(ImVec2(0.f, 10.f));
	}
}
