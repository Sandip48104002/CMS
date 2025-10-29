#pragma once
#include <vector>
#include <string>

struct Model {
    std::vector<double> weights; // 7 weights
    double bias;
};

Model train_model(const std::vector<std::vector<double>>& X,
                  const std::vector<double>& y);

void save_model(const Model& model, const std::string& filename);
Model load_model(const std::string& filename);
