// ◦ Xyz ◦

#include "OneNeuron.h"
#include <Logs.h>
#include <Common/Common.h>

namespace Examples
{
	OneNeuron::OneNeuron()
	{
	}
	
	void OneNeuron::Training(const std::vector<Example>& examples)
	{
		PRINT("Begin training.");

		_neuron.weight = Engine::Random(-1.f, 1.f);
		_neuron.bias = Engine::Random(-1.f, 1.f);
		PRINT("Neuron initial parameters: w: {}, b: {}", _neuron.weight, _neuron.bias);

		PRINT("End training. Count examples: {}", examples.size());

		PRINT("Final initial parameters: w: {}, b: {}", _neuron.weight, _neuron.bias);
	}
	
	void OneNeuron::Tests(int testValue, const std::vector<Example>& examples)
	{
		PRINT("Begin Tests.");
		PRINT("middle value: {}", testValue);

		size_t countError = 0;

		for (const auto& example : examples) {
			float category = 0.f;
			float prediction = Test(example);

			if (prediction >= 0.5f) {
				category = 1.f;
			}
			else {
				category = 0.f;
			}

			if (example.category >= category) {
				PRINT("{}{}{} cat: {}", example.value, (example.value >= testValue ? ">=" : "<"), testValue, (example.category >= 1.f ? "True" : "False"));
			}
			else {
				++countError;
				PRINT("{}{}{} cat: {} PREDICTION: {}", example.value, (example.value >= testValue ? ">=" : "<"), testValue, (example.category >= 1.f ? "true" : "FALSE"), prediction);
			}
		}

		PRINT("End Tests. error {} of {}", countError, examples.size());
	}

	float OneNeuron::Test(const Example& example)
	{
		float value = example.value * _neuron.weight + _neuron.bias;
		float prediction = Sigmoid(value);
		return prediction;
	}

	float OneNeuron::Sigmoid(float value)
	{
		return 1.f / (1.f + std::exp(-value));
	}
}
