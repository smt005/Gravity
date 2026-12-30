// ◦ Xyz ◦
#pragma once

#include <vector>
#include <Common/Common.h>

namespace Examples
{
	void OneNeuronWeightsWindow();

	class OneNeuronWeights
	{
	public:
		inline static double False = 0.1;
		inline static double True = 1.0;

		using Sample = std::vector<double>;
		struct Example
		{
			Sample values = { False, False, False, False, False,
								False, False, False, False, False,
								False, False, False, False, False,
								False, False, False, False, False,
								False, False, False, False, False };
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

				for (int i = 0; i < weights.size(); ++i) {
					weights[i] = Engine::Random(-1.0, 1.0);
				}

				bias = Engine::Random(-1.0, 1.0);
			}
		};

	public:
		OneNeuronWeights();
		void Train(const std::vector<Example>& examples);
		double Tests(const Example& example);
		void PrintWeight();

	private:
		double Sigmoid(double value);
		double Test(const Example& example);
		void ChangeWeight(const Example& example);
		void Training(const std::vector<Example>& examples);

	public:
		Neuron _neuron;
		double lRate = 0.0001f;
	};
}
