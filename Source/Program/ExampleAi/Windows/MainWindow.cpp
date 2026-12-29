// ◦ Xyz ◦

#include "MainWindow.h"
#include <Screen.h>
#include <imgui.h>
#include <Logs.h>

#include "../Examples/OneNeuron.h"

namespace AiWindows
{
	static std::vector<Examples::OneNeuron::Example> GenerateTests(float middleValue, float minValue, float maxValue, size_t countExamples)
	{
		std::vector<Examples::OneNeuron::Example> examples;
		examples.reserve(countExamples);

		for (size_t count = 0; count < countExamples; ++count) {
			auto& example = examples.emplace_back();
			example.value = Engine::Random(minValue, maxValue);

			if (example.value >= middleValue) {
				example.category = 1.f;
			}
			else {
				example.category = 0.f;
			}
		}

		return examples;
	}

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
		static int testValue = static_cast<int>(Engine::Random(-50.f, 50.f));
		static Examples::OneNeuron templateClass;

		ImGui::Dummy(ImVec2(0.f, 10.f));
		ImGui::Text("Тестовое значение: %d", testValue);

		ImGui::Dummy(ImVec2(0.f, 10.f));
		if (ImGui::Button("Training##training_btn", ImVec2(100.f, 20.f))) {
			auto exaples = GenerateTests(testValue, -100.f, 100.f, 10);
			templateClass.Training(exaples);
		}

		ImGui::Dummy(ImVec2(0.f, 10.f));
		if (ImGui::Button("Tests##tests_btn", ImVec2(100.f, 20.f))) {
			auto exaples = GenerateTests(testValue, -1000.f, 1000.f, 1000);
			templateClass.Tests(testValue, exaples);
		}

		ImGui::Dummy(ImVec2(0.f, 10.f));
	}
}
