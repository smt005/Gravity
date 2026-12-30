// ◦ Xyz ◦

#include "MainWindow.h"
#include <Screen.h>
#include <imgui.h>
#include <Logs.h>

#include "../Examples/OneNeuron.h"
#include "../Examples/OneNeuronWeights.h"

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

		//const auto size = ImGui::GetWindowSize();
		//const ImVec2 pos = { ScreenParams::Width() / 2.f - size.x, ScreenParams::Height() / 2.f - size.y };
		const ImVec2 pos(100.f, 100.f);
		ImGui::SetWindowPos(pos);
	}

	void MainWindow::Render()
	{
		//Examples::OneNeuronWindow();
		Examples::OneNeuronWeightsWindow();
	}
}
