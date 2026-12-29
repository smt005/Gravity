// ◦ Xyz ◦

#include "MainWindow.h"
#include <Screen.h>
#include <imgui.h>
#include <Logs.h>

#include "../Examples/OneNeuron.h"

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
		static float widthBth = 160.f;
		static float heightBtn = 26.f;
		static ImVec2 sizeBtn(widthBth, heightBtn);

		static int testValue = 0;
		static Examples::OneNeuron templateClass;
		static std::vector<Examples::OneNeuron::Example> exampleLearn;
		static std::vector<Examples::OneNeuron::Example> examples;

		ImGui::Text("Тестовое значение: %d", testValue);
		
		ImGui::Dummy(ImVec2(0.f, 10.f));

		if (ImGui::Button("Generate value##generate_value_btn", sizeBtn)) {
			int value = static_cast<int>(Engine::Random(-150.f, 150.f));
			testValue = value;
		}

		if (ImGui::Button("Generate training##generate_training_btn", sizeBtn)) {
			std::vector<Examples::OneNeuron::Example> tempExamples = templateClass.GenerateTests(testValue, -10000.f, 10000.f, 5000);
			exampleLearn = std::move(tempExamples);

			if (examples.empty()) {
				examples = exampleLearn;
			}
		}

		if (ImGui::Button("Generate tests##generate_tests_btn", sizeBtn)) {
			std::vector<Examples::OneNeuron::Example> tempExamples = templateClass.GenerateTests(testValue, -10000.f, 10000.f, 5000);
			examples = std::move(tempExamples);
		}

		ImGui::Dummy(ImVec2(0.f, 10.f));

		if (ImGui::Button("Training##training_btn", sizeBtn)) {
			templateClass.Train(testValue, exampleLearn);
		}

		if (ImGui::Button("Tests##tests_btn", sizeBtn)) {
			templateClass.Tests(testValue, examples);
		}
	}
}
