// ◦ Xyz ◦
#pragma once

#include <vector>

namespace Examples
{
	void OneNeuronWeightsWindow();

	class OneNeuronWeights
	{
	public:
		using Sample = std::vector<std::vector<double>>;
		struct Example
		{
			Sample values = {
							{ 0.0, 0.0, 0.0, 0.0, 0.0 },
							{ 0.0, 0.0, 0.0, 0.0, 0.0 },
							{ 0.0, 0.0, 0.0, 0.0, 0.0 },
							{ 0.0, 0.0, 0.0, 0.0, 0.0 },
							{ 0.0, 0.0, 0.0, 0.0, 0.0 } };
			double category = 0;	//	{0.f, 1.f} горизоньально, вертикально
		};
	
	private:
		struct Neuron
		{
			std::vector<double> weights;
			double bias = 0.f;

			Neuron()
			{
				weights.resize(25, 0.0);
			}
		};

	public:
		OneNeuronWeights();
		void Train(const std::vector<Example>& examples);
		void Tests(const std::vector<Example>& examples);
		std::vector<Examples::OneNeuronWeights::Example> GenerateTests(float middleValue, float minValue, float maxValue, size_t countExamples);

	private:
		double Sigmoid(double value);
		double Test(const Example& example);
		double ChangeWeight(const Example& example);
		void Training(const std::vector<Example>& examples);

	private:
		Neuron _neuron;
		double lRate = 0.001f;
	};
}
