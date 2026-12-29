// ◦ Xyz ◦
#pragma once

#include <vector>

namespace Examples
{
	void OneNeuronWindow();

	class OneNeuron
	{
	public:
		struct Example
		{
			int value = 0;		//	[-100500, +100500]
			double category = 0;	//	{0.f, 1.f}
		};
	
	private:
		struct Neuron
		{
			double weight = 0.f;
			double bias = 0.f;
		};

	public:
		OneNeuron();
		void Train(int testValue, const std::vector<Example>& examples);
		void Tests(int testValue, const std::vector<Example>& examples);
		std::vector<Examples::OneNeuron::Example> GenerateTests(float middleValue, float minValue, float maxValue, size_t countExamples);

	private:
		double Sigmoid(double value);
		double Test(const Example& example);
		double ChangeWeight(const Example& example);
		void Training(const std::vector<Example>& examples);

	private:
		Neuron _neuron;
		double lRate = 0.0001f;
	};
}
