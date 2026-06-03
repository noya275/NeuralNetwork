# NeuralNetwork

A multi-layer perceptron (MLP) in C++ for handwritten digit recognition.

## How it works

| Module | Role |
|--------|------|
| `Matrix` | Core matrix class — stores data and supports arithmetic operations |
| `Activation` | Activation functions (ReLU, Softmax) applied between layers |
| `Dense` | A single fully-connected layer (weights, bias, activation function) |
| `MlpNetwork` | Assembles the layers into a complete network and runs inference |

The network takes a flattened 28×28 pixel image as input and outputs the predicted digit (0–9).

## Usage

```bash
make
./mlpnetwork <weights_dir> <images_file>
```
