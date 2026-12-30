// ◦ Xyz ◦

#include "OneNeuronWeights.h"
#include <list>
#include <imgui.h>
#include <Logs.h>

namespace Examples
{
	static void ShowTable(const Examples::OneNeuronWeights::Example& data)
	{
		if (data.values.empty()) {
			return;
		}

		size_t columns = 5;
		size_t rows = 5;

		constexpr ImGuiTableFlags flags =
			ImGuiTableFlags_Borders |
			ImGuiTableFlags_RowBg |
			ImGuiTableFlags_Resizable |
			ImGuiTableFlags_SizingStretchSame |
			ImGuiTableFlags_ScrollX |
			ImGuiTableFlags_ScrollY;

		if (ImGui::BeginTable("DataTable", static_cast<int>(columns), flags, ImVec2(0.0f, 100.0f))) {
			for (size_t row = 0; row < rows; ++row) {
				ImGui::TableNextRow();

				for (size_t col = 0; col < columns; ++col) {
					ImGui::TableSetColumnIndex(static_cast<int>(col));
					ImGui::Text("%.0f", data.values[row * 5 + col]);
				}
			}

			ImGui::EndTable();
		}
	}

	std::vector<Examples::OneNeuronWeights::Example> GenerateExampleLearn()
	{
		std::vector<Examples::OneNeuronWeights::Example> temp;

		// Горизонтально
		for (int r = 0; r < 5; ++r) {
			for (int c = 0; c < 4; ++c) {
				auto& example = temp.emplace_back();
				example.values.resize(25, Examples::OneNeuronWeights::False);

				example.values[r * 5 + c] = Examples::OneNeuronWeights::True;
				example.values[r * 5 + c + 1] = Examples::OneNeuronWeights::True;
				example.category = 0.0;
			}
		}

		// Вертикально
		for (int r = 0; r < 4; ++r) {
			for (int c = 0; c < 5; ++c) {
				auto& example = temp.emplace_back();
				example.values.resize(25, Examples::OneNeuronWeights::False);

				example.values[r * 5 + c] = Examples::OneNeuronWeights::True;
				example.values[(r + 1) * 5 + c] = Examples::OneNeuronWeights::True;
				example.category = 1.0;
			}
		}

		// Отображение
		/*{
			for (auto& example : temp) {
				PRINT("Category: {}", example.category);

				for (size_t row = 0; row < 5; ++row) {
					for (size_t col = 0; col < 5; ++col) {
						std::cout << example.values[row * 5 + col] << " ";
					}

					std::cout << std::endl;
				}
			}
		}*/

		const size_t countTemp = temp.size();

		std::vector<Examples::OneNeuronWeights::Example> exampleLearn;
		exampleLearn.reserve(countTemp);

		while (!temp.empty()) {
			size_t index = std::rand() % temp.size();
			exampleLearn.emplace_back(std::move(temp[index]));

			std::swap(temp.back(), temp[index]);
			temp.resize(temp.size() - 1);
		}

		// Отображение
		{
			int i = 0;
			for (auto& example : exampleLearn) {
				PRINT("[{}]: Category: {}", i, example.category);
				++i;

				for (size_t row = 0; row < 5; ++row) {
					for (size_t col = 0; col < 5; ++col) {
						std::cout << example.values[row * 5 + col] << " ";
					}

					std::cout << std::endl;
				}
			}
		}

		PRINT("Count : {}", exampleLearn.size());
		return exampleLearn;
	}

	void OneNeuronWeightsWindow()
	{
		static float widthBth = 160.f;
		static float heightBtn = 26.f;
		static ImVec2 sizeBtn(widthBth, heightBtn);

		static Examples::OneNeuronWeights templateClass;
		static std::vector<Examples::OneNeuronWeights::Example> exampleLearn;
		static Examples::OneNeuronWeights::Example example;
		static bool isVertical = true;
		static std::string resultStr;

		if (ImGui::Button("Reset neuron##reset_neuron_btn", sizeBtn)) {
			Examples::OneNeuronWeights temp;
			std::swap(templateClass, temp);
			templateClass.PrintWeight();
		}

		if (ImGui::Button("Generate training##generate_training_btn", sizeBtn)) {
			exampleLearn = GenerateExampleLearn();
		}

		if (ImGui::Button("Training##training_btn", sizeBtn)) {
			if (exampleLearn.empty()) {
				exampleLearn = GenerateExampleLearn();
			}

			templateClass.Train(exampleLearn);
		}

		ImGui::Dummy(ImVec2(0.f, 10.f));

		if (ImGui::Button("Tests##tests_btn", sizeBtn) && !exampleLearn.empty()) {
			int index = std::rand() % exampleLearn.size();

			if (index >= 0 && index < exampleLearn.size()) {
				example = exampleLearn[index];
				isVertical = templateClass.Tests(example);
			}
		}

		ImGui::InputDouble("factor: ", &templateClass.lRate);
		
		ImGui::Separator();
		{
			ImVec4 blueColor(0.5f, 0.5f, 1.f, 1.f);
			ImVec4 greenColor(0.f, 1.f, 0.f, 1.f);
			resultStr = isVertical ? "Результат: Вертикально" : "Результат: Горизонтально";

			ImGui::TextColored(isVertical ? greenColor : blueColor, resultStr.data());
		}
		{
			ImVec4 redColor(1.0f, 0.f, 0.f, 1.f);
			ImVec4 greenColor(0.f, 1.f, 0.f, 1.f);
			resultStr = isVertical == example.category ? "Результат: Правильно" : "Результат: Ошибка";

			ImGui::TextColored(isVertical == example.category ? greenColor : redColor, resultStr.data());
		}
		{
			static std::string_view categotyStr;
			ImVec4 color;
			if (example.category) {
				categotyStr = "Вертикально";
				color.x = 0.f;
				color.y = 1.f;
				color.z = 0.f;
				color.w = 1.f;
			}
			else {
				categotyStr = "Горизонтально";
				color.x = 0.5f;
				color.y = 0.5f;
				color.z = 1.f;
				color.w = 1.f;
			}

			ImGui::Dummy(ImVec2(0.f, 10.f));
			ImGui::TextColored(color, categotyStr.data());

			ImGui::Dummy(ImVec2(0.f, 1.f));
			ShowTable(example);
		}
	}

	OneNeuronWeights::OneNeuronWeights()
	{
		PrintWeight();
	}
	
	void OneNeuronWeights::Train(const std::vector<Example>& examples)
	{
		PRINT("Begin training.");
		Training(examples);


		PRINT("Final initial parameters");

		PrintWeight();
	}
	
	double OneNeuronWeights::Tests(const Example& example)
	{
		PRINT("Begin Tests.");

		double category = 0.0;
		double prediction = Test(example);

		if (prediction >= 0.5) {
			category = 1.0;
		}
		else {
			category = 0.0;
		}

		if (example.category == category) {
			PRINT("{} OK, PREDICTION: {}", (example.category >= 1.f ? "Vertical" : "Horizont"), prediction);
			
		}
		else {
			PRINT("{} ERROR, PREDICTION: {}",  (example.category >= 1.f ? "Vertical" : "Horizont"), prediction);
			
		}

		PRINT("End Tests.");
		return category;
	}

	double OneNeuronWeights::Test(const Example& example)
	{
		double value = 0.0f;
		int countW = _neuron.weights.size();

		for (int i = 0; i < countW; ++i) {
			value += example.values[i] * _neuron.weights[i] + _neuron.bias;
		}

		double prediction = Sigmoid(value);
		return prediction;
	}
	
	double OneNeuronWeights::Sigmoid(double value)
	{
		return 1.0 / (1.0 + std::exp(-value));
	}

	void OneNeuronWeights::ChangeWeight(const Example& example)
	{
		double value = 0.0f;
		const int countW = _neuron.weights.size();

		for (int i = 0; i < countW; ++i) {
			value += example.values[i] * _neuron.weights[i] + _neuron.bias;
		}
		
		double prediction = Sigmoid(value);

		for (int i = 0; i < countW; ++i) {
			double dW = (prediction - example.category) * example.values[i];
			_neuron.weights[i] = _neuron.weights[i] - lRate * dW;
		}

		double db = prediction - example.category;
		_neuron.bias = _neuron.bias - lRate * db;
	}

	void OneNeuronWeights::Training(const std::vector<Example>& examples)
	{
		{
			size_t count = examples.size();

			for (int i = 0; i < count * 10000; ++i) {
				int index = std::rand() % examples.size();
				ChangeWeight(examples[index]);
			}
		}
	}

	void OneNeuronWeights::PrintWeight()
	{
		for (size_t row = 0; row < 5; ++row) {
			for (size_t col = 0; col < 5; ++col) {
				std::cout << _neuron.weights[row * 5 + col] << " ";
			}

			std::cout << std::endl;
		}

		PRINT("b: {}", _neuron.bias);
	}
}
