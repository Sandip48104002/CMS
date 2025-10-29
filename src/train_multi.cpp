#include "../include/learning.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>

int main() {
    const int N_QUERIES = 5;
    const int N_FEATURES = 7;
    const int N_SAMPLES = 50;

    std::vector<std::string> queryNames = {"HH", "SS", "FC", "ENT", "CARD"};
    std::ofstream out("data/weights_multi.csv");
    out << "Query,w0,w1,w2,w3,w4,w5,w6,bias\n";

    for (int q = 0; q < N_QUERIES; q++) {
        std::vector<std::vector<double>> X;
        std::vector<double> y;

        for (int i = 0; i < N_SAMPLES; i++) {
            std::vector<double> f(N_FEATURES);
            for (auto &v : f) v = (rand() % 1000) / 1000.0; // normalized features

            double label = 0;
            // Simulated query-specific relationships
            if (q == 0) label = 2*f[0] + 1.5*f[1] - 0.3*f[2];         // HH
            if (q == 1) label = 1.2*f[4] + 1.5*f[5];                  // SS
            if (q == 2) label = 1.8*f[2] + 1.0*f[4];                  // FC
            if (q == 3) label = 2.2*f[2] + 0.8*f[3] + 0.4*f[6];       // ENT
            if (q == 4) label = 1.0*f[4] + 1.0*f[3] + 0.5*f[5];       // CARD

            y.push_back(label / 3.0);
            X.push_back(f);
        }

        Model model = train_model(X, y);
        out << queryNames[q];
        for (auto w : model.weights) out << "," << w;
        out << "," << model.bias << "\n";
    }

    std::cout << "Trained and saved weights for 5 queries → data/weights_multi.csv ✅\n";
}
