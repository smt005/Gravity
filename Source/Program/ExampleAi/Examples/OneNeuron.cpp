// ◦ Xyz ◦

#include "OneNeuron.h"
#include <imgui.h>
#include <Logs.h>
#include <Common/Common.h>

namespace Examples
{
	void OneNeuronWindow()
	{
		static float widthBth = 160.f;
		static float heightBtn = 26.f;
		static ImVec2 sizeBtn(widthBth, heightBtn);

		static int testValue = 0;
		static Examples::OneNeuron templateClass;
		static std::vector<Examples::OneNeuron::Example> exampleLearn;
		static std::vector<Examples::OneNeuron::Example> examples;
		static bool generateExampleLearn = true;
		static bool generateExample = true;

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
			if (generateExampleLearn) {
				std::vector<Examples::OneNeuron::Example> tempExamples = templateClass.GenerateTests(testValue, -10000.f, 10000.f, 5000);
				exampleLearn = std::move(tempExamples);
			}
			templateClass.Train(testValue, exampleLearn);
		}
		ImGui::SameLine();
		ImGui::Checkbox("##generateExampleLearn", &generateExampleLearn);


		if (ImGui::Button("Tests##tests_btn", sizeBtn)) {
			if (generateExample) {
				std::vector<Examples::OneNeuron::Example> tempExamples = templateClass.GenerateTests(testValue, -10000.f, 10000.f, 5000);
				examples = std::move(tempExamples);
			}

			templateClass.Tests(testValue, examples);
		}
		ImGui::SameLine();
		ImGui::Checkbox("##generateExample", &generateExample);
	}

	OneNeuron::OneNeuron()
	{
		_neuron.weight = Engine::Random(-1.0, 1.0);
		_neuron.bias = Engine::Random(-1.0, 1.0);
	}
	
	void OneNeuron::Train(int testValue, const std::vector<Example>& examples)
	{
		PRINT("Begin training.");
		PRINT("Neuron initial parameters: w: {}, b: {}", _neuron.weight, _neuron.bias);

		PRINT("End training. Count examples: {}", examples.size());

		Training(examples);

		PRINT("Final initial parameters: value: {} w: {}, b: {}", testValue, _neuron.weight, _neuron.bias);
	}
	
	void OneNeuron::Tests(int testValue, const std::vector<Example>& examples)
	{
		PRINT("Begin Tests.");
		PRINT("middle value: {}", testValue);

		size_t countError = 0;

		for (const auto& example : examples) {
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
		}

		PRINT("End Tests. value: {} error: {} of {}   w: {} b: {}", testValue, countError, examples.size(), _neuron.weight, _neuron.bias);
	}

	std::vector<Examples::OneNeuron::Example> OneNeuron::GenerateTests(float middleValue, float minValue, float maxValue, size_t countExamples)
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

	double OneNeuron::Test(const Example& example)
	{
		double value = example.value * _neuron.weight + _neuron.bias;
		double prediction = Sigmoid(value);
		return prediction;
	}
	
	double OneNeuron::Sigmoid(double value)
	{
		return 1.0 / (1.0 + std::exp(-value));
	}

	double OneNeuron::ChangeWeight(const Example& example)
	{
		double value = example.value * _neuron.weight + _neuron.bias;
		double prediction = Sigmoid(value);

		double dW = (prediction - example.category) * example.value;
		double db = prediction - example.category;

		_neuron.weight = _neuron.weight - lRate * dW;
		_neuron.bias = _neuron.bias - lRate * db;

		return prediction;
	}

	void OneNeuron::Training(const std::vector<Example>& examples)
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
