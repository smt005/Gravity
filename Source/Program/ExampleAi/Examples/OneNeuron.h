// ◦ Xyz ◦
#pragma once

#include <vector>

namespace Examples
{
	class OneNeuron
	{
	public:
		struct Example
		{
			int value = 0;		//	[-100500, +100500]
			float category = 0;	//	{0.f, 1.f}
		};
	
	private:
		struct Neuron
		{
			float weight = 0.f;
			float bias = 0.f;

			float zValue = 0.f;
			float probability = 0.f;
			float loss = 0.f;
		};

	public:
		OneNeuron();
		void Training(const std::vector<Example>& examples);
		void Tests(int testValue, const std::vector<Example>& examples);
		float Test(const Example& example);

	private:
		float Sigmoid(float value);

	private:
		Neuron _neuron;
	};
}
