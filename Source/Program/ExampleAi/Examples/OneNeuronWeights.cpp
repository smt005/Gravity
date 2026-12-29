// ◦ Xyz ◦

#include "OneNeuronWeights.h"
#include <imgui.h>
#include <Logs.h>
#include <Common/Common.h>

namespace Examples
{
	static void ShowTable(const Examples::OneNeuronWeights::Example& data)
	{
		if (data.values.empty()) {
			return;
		}

		size_t columns = 0;

		for (const auto& row : data.values)
			columns = std::max(columns, row.size());

		if (columns == 0) {
			return;
		}

		constexpr ImGuiTableFlags flags =
			ImGuiTableFlags_Borders |
			ImGuiTableFlags_RowBg |
			ImGuiTableFlags_Resizable |
			ImGuiTableFlags_SizingStretchSame |
			ImGuiTableFlags_ScrollX |
			ImGuiTableFlags_ScrollY;

		if (ImGui::BeginTable("DataTable", static_cast<int>(columns), flags, ImVec2(0.0f, 100.0f))) {
			for (size_t row = 0; row < data.values.size(); ++row) {
				ImGui::TableNextRow();

				for (size_t col = 0; col < columns; ++col) {
					ImGui::TableSetColumnIndex(static_cast<int>(col));

					if (col < data.values[row].size()) {
						ImGui::Text("%.0f", data.values[row][col]);
					}
				}
			}

			ImGui::EndTable();
		}
	}

	std::vector<Examples::OneNeuronWeights::Example> GenerateExampleLearn()
	{
		std::vector<Examples::OneNeuronWeights::Example> exampleLearn;

		// Горизонтально
		for (int r = 0; r < 5; ++r) {
			for (int i = 0; i < 4; ++i) {
				auto& example = exampleLearn.emplace_back();
				example.values[r][i] = 1.0;
				example.values[r][i + 1] = 1.0;
				example.category = 0.0;
			}
		}

		// Вертикально
		for (int c = 0; c < 5; ++c) {
			for (int i = 0; i < 4; ++i) {
				auto& example = exampleLearn.emplace_back();
				example.values[i][c] = 1.0;
				example.values[i + 1][c] = 1.0;
				example.category = 1.0;
			}
		}

		// Отображение
		for (auto& example : exampleLearn) {
			PRINT("Category: {}", example.category);

			for (size_t row = 0; row < 5; ++row) {	
				for (size_t col = 0; col < 5; ++col) {
					std::cout << example.values[row][col] << " ";
				}

				std::cout << std::endl;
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

		if (ImGui::Button("Generate training##generate_training_btn", sizeBtn)) {
			exampleLearn = GenerateExampleLearn();
		}
		if (ImGui::Button("Training##training_btn", sizeBtn)) {
			if (exampleLearn.empty()) {
				exampleLearn = GenerateExampleLearn();
			}
		}

		ImGui::Dummy(ImVec2(0.f, 10.f));

		if (ImGui::Button("Tests##tests_btn", sizeBtn) && !exampleLearn.empty()) {
			int index = std::rand() % exampleLearn.size();

			if (index >= 0 && index < exampleLearn.size()) {
				example = exampleLearn[index];
			}
			else {
				LOG_BREAK("FAIL");
			}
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
		for (auto& weight : _neuron.weights) {
			weight = Engine::Random(-1.0, 1.0);
		}
		_neuron.bias = Engine::Random(-1.0, 1.0);
	}
	
	void OneNeuronWeights::Train(const std::vector<Example>& examples)
	{
		PRINT("Begin training.");
		//PRINT("Neuron initial parameters: w: {}, b: {}", _neuron.weight, _neuron.bias);

		//PRINT("End training. Count examples: {}", examples.size());

		//Training(examples);

		PRINT("Final initial parameters: w: {}, b: {}", _neuron.weights, _neuron.bias);
	}
	
	void OneNeuronWeights::Tests(const std::vector<Example>& examples)
	{
		PRINT("Begin Tests.");

		size_t countError = 0;

		/*for (const auto& example : examples) {
			double category = 0.0;
			double prediction = Test(example);

			if (prediction >= 0.5) {
				category = 1.0;
			}
			else {
				category = 0.0;
			}

			if (example.category >= category) {
				//PRINT("{}{}{} cat: {}", example.value, (example.value >= testValue ? ">=" : "<"), testValue, (example.category >= 1.f ? "True" : "False"));
			}
			else {
				++countError;
				PRINT("{}{}{} cat: {} PREDICTION: {}", example.value, (example.value >= testValue ? ">=" : "<"), testValue, (example.category >= 1.f ? "true" : "FALSE"), prediction);
			}
		}*/

		PRINT("End Tests. error: {} of {}   w: {} b: {}", countError, examples.size(), _neuron.weights, _neuron.bias);
	}

	std::vector<Examples::OneNeuronWeights::Example> OneNeuronWeights::GenerateTests(float middleValue, float minValue, float maxValue, size_t countExamples)
	{
		std::vector<Examples::OneNeuronWeights::Example> examples;
		/*examples.reserve(countExamples);

		for (size_t count = 0; count < countExamples; ++count) {
			auto& example = examples.emplace_back();
			example.value = Engine::Random(minValue, maxValue);

			if (example.value >= middleValue) {
				example.category = 1.f;
			}
			else {
				example.category = 0.f;
			}
		}*/

		return examples;
	}

	double OneNeuronWeights::Test(const Example& example)
	{
		double value = 0;// example.value* _neuron.weight + _neuron.bias;
		double prediction = Sigmoid(value);
		return prediction;
	}
	
	double OneNeuronWeights::Sigmoid(double value)
	{
		return 1.0 / (1.0 + std::exp(-value));
	}

	double OneNeuronWeights::ChangeWeight(const Example& example)
	{
		//double value = example.value * _neuron.weight + _neuron.bias;
		double prediction = 0;// Sigmoid(value);

		//double dW = (prediction - example.category) * example.value;
		//double db = prediction - example.category;

		//_neuron.weight = _neuron.weight - lRate * dW;
		//_neuron.bias = _neuron.bias - lRate * db;

		return prediction;
	}

	void OneNeuronWeights::Training(const std::vector<Example>& examples)
	{
		{
			size_t count = examples.size();

			for (int i = 0; i < count; ++i) {
				for (int j = 0; j < count; ++j) {
					ChangeWeight(examples[j]);
				}

				PRINT(": {}/{}", i, count);
			}
		}
	}
}
