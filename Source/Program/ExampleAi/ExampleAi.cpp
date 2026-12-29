// ◦ Xyz ◦

#include "ExampleAi.h"

#include <Files/FileManager.h>
#include <GuiWindow/GuiStyle.h>
#include <GuiWindow/GuiWindows.h>
#include <Callback/VirtualKey.h>
#include <Draw/Draw.h>
#include <Logs.h>

#include "Windows/MainWindow.h"

Engine::Program::Uptr instanceProgram = Engine::Program::MakeProgram<ExampleAi>();

bool ExampleAi::InitFileManagers(std::string_view params)
{
	Engine::FileManager::Make("write");
	Engine::FileManager::Make("base", "../../Source/Resources/Files");
	return true;
}

bool ExampleAi::Init(std::string_view params)
{
	InitCallback();
	InitWidows();

	return true;
}

void ExampleAi::OnClose() {}
void ExampleAi::Update(double deltaTime) {}
void ExampleAi::OnResize() {}
void ExampleAi::Draw() {
	Engine::Draw::ClearColor();
}

void ExampleAi::InitCallback()
{
	using namespace Engine;

	Callback::Add(Callback::Type::PRESS_KEY, [this](const Callback::EventData& data) {
		if (data.key == VirtualKey::ESCAPE) {
			Core::Close();
		}
	});
}

template <typename Twindow>
void OpenWindow(const std::string& nameWindow)
{
	if (nameWindow == Engine::ExtractClassName(typeid(Twindow).name())) {
		Engine::GuiWindows::SwitchVisibleWindow<Twindow>();
	}
}

void ExampleAi::InitWidows()
{
	Windows::LoadGuiStyle();
	Engine::GuiWindows::SwitchVisibleWindow<AiWindows::MainWindow>();
}
