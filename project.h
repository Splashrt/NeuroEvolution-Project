#ifndef NEURAL_NETWORK_H
#define NEURAL_NETWORK_H

#include "splashkit.h"
#include "splashkit-arrays.h"
#include <cmath>
#include <fstream>

const int INPUT_LAYER_SIZE = 24;
const int HIDDEN_LAYER_SIZE = 20;
const int OUTPUT_LAYER_SIZE = 5;

float tanh(float x)
{
    float numerator;
    float denominator;

    numerator = (std::exp(x) - std::exp(-x));
    denominator = (std::exp(x) + std::exp(-x));

    return numerator / denominator;
}

class NN
{
private:
    fixed_array<float, INPUT_LAYER_SIZE> input_values;

    // holds edge and node attributes
    fixed_array<fixed_array<float, INPUT_LAYER_SIZE>, HIDDEN_LAYER_SIZE> hidden_weights;
    fixed_array<float, HIDDEN_LAYER_SIZE> hidden_bias;

    // holds the hidden layer values without the activation applied
    fixed_array<float, HIDDEN_LAYER_SIZE> hidden_aggregate;

    // holds edge and node attributes for the output layer
    fixed_array<fixed_array<float, OUTPUT_LAYER_SIZE>, HIDDEN_LAYER_SIZE> output_weights;
    fixed_array<float, OUTPUT_LAYER_SIZE> output_bias;

    // final values
    fixed_array<float, OUTPUT_LAYER_SIZE> output_aggregate;
    fixed_array<float, OUTPUT_LAYER_SIZE> output_values;

public:
    NN()
    {
        // optional: initialise weights/biases to small random values or zero

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            hidden_bias[i] = 0;
            for (int j = 0; j < INPUT_LAYER_SIZE; j++)
            {
                hidden_weights[i][j] = (rnd() * 2.0) - 1.0;
            }
        }

        for (int i = 0; i < OUTPUT_LAYER_SIZE; i++)
        {
            output_bias[i] = 0;
            for (int j = 0; j < HIDDEN_LAYER_SIZE; j++)
            {
                output_weights[j][i] = (rnd() * 2.0) - 1.0;
            }
        }
    }

    fixed_array<float, OUTPUT_LAYER_SIZE> forward_pass(fixed_array<float, INPUT_LAYER_SIZE> &input_values)
    {
        float neuron_aggregate;

        // input to hidden
        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            neuron_aggregate = 0;

            for (int j = 0; j < INPUT_LAYER_SIZE; j++)
            {
                neuron_aggregate += hidden_weights[i][j] * input_values[j];
            }

            hidden_aggregate[i] = neuron_aggregate + hidden_bias[i];

            hidden_aggregate[i] = tanh(hidden_aggregate[i]);
        }

        // hidden to output
        for (int i = 0; i < OUTPUT_LAYER_SIZE; i++)
        {
            neuron_aggregate = 0;

            for (int j = 0; j < HIDDEN_LAYER_SIZE; j++)
            {
                neuron_aggregate += output_weights[j][i] * hidden_aggregate[j];
            }

            output_values[i] = neuron_aggregate + output_bias[i];
        }

        // activation applied
        for (int i = 0; i < OUTPUT_LAYER_SIZE; i++)
        {
            output_aggregate[i] = output_values[i];

            output_aggregate[i] = tanh(output_aggregate[i]);
                }

        return output_aggregate;
    }

    void mutate(float strength)
    {
        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            for (int j = 0; j < INPUT_LAYER_SIZE; j++)
            {
                hidden_weights[i][j] += ((rnd() * 2.0) - 1.0) * ((rnd() * 2 - 1) * strength);
            }
        }

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            if (rnd() < strength)
            {
                hidden_bias[i] += ((rnd() * 2.0) - 1.0) * strength;
            }
        }

        for (int i = 0; i < OUTPUT_LAYER_SIZE; i++)
        {
            for (int j = 0; j < HIDDEN_LAYER_SIZE; j++)
            {
                output_weights[j][i] += ((rnd() * 2.0) - 1.0) * ((rnd() * 2 - 1) * strength);
            }
        }

        for (int i = 0; i < OUTPUT_LAYER_SIZE; i++)
        {
            if (rnd() < strength)
            {
                output_bias[i] += ((rnd() * 2.0) - 1.0) * strength;
            }
        }
    }

    void save(const std::string &path)
    {
        std::ofstream out(path, std::ios::binary);

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            for (int j = 0; j < INPUT_LAYER_SIZE; j++)
            {
                out.write((char *)&hidden_weights[i][j], sizeof(float));
            }
        }

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            out.write((char *)&hidden_bias[i], sizeof(float));
        }

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            for (int j = 0; j < OUTPUT_LAYER_SIZE; j++)
            {
                out.write((char *)&output_weights[i][j], sizeof(float));
            }
        }

        for (int i = 0; i < OUTPUT_LAYER_SIZE; i++)
        {
            out.write((char *)&output_bias[i], sizeof(float));
        }
    }

    void load(const std::string &path)
    {
        std::ifstream in(path, std::ios::binary);

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            for (int j = 0; j < INPUT_LAYER_SIZE; j++)
            {
                in.read((char *)&hidden_weights[i][j], sizeof(float));
            }
        }

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            in.read((char *)&hidden_bias[i], sizeof(float));
        }

        for (int i = 0; i < HIDDEN_LAYER_SIZE; i++)
        {
            for (int j = 0; j < OUTPUT_LAYER_SIZE; j++)
            {
                in.read((char *)&output_weights[i][j], sizeof(float));
            }
        }

        for (int i = 0; i < OUTPUT_LAYER_SIZE; i++)
        {
            in.read((char *)&output_bias[i], sizeof(float));
        }
    }
};

#endif