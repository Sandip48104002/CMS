#include "../include/controller.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

int main() {
    std::string query;
    std::cout << "Enter query type (HH / SS / FC / ENT / CARD): ";
    std::cin >> query;

    std::ifstream fw("data/weights_multi.csv");
    if (!fw.is_open()) {
        std::cerr << "Error: cannot open data/weights_multi.csv\n";
        return 1;
    }

    std::string line;
    getline(fw, line); // skip header
    Model model;
    bool found = false;

    // find model for requested query
    while (std::getline(fw, line)) {
        std::stringstream ss(line);
        std::string name;
        std::getline(ss, name, ',');
        if (name == query) {
            std::string val;
            std::vector<double> w;
            while (std::getline(ss, val, ',')) {
                if (!val.empty()) w.push_back(std::stod(val));
            }
            model.bias = w.back();
            w.pop_back();
            model.weights = w;
            found = true;
            break;
        }
    }

    if (!found) {
        std::cerr << "Error: Query type not found in model file.\n";
        return 1;
    }

    std::ifstream f("data/features.csv");
    if (!f.is_open()) {
        std::cerr << "Error: cannot open data/features.csv\n";
        return 1;
    }

    getline(f, line); // skip header
    std::vector<SketchFeatures> feats;
    while (std::getline(f, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string token;
        SketchFeatures x;
        std::getline(ss, token, ','); // Switch ID
        std::getline(ss, token, ','); x.cmax_T = std::stod(token);
        std::getline(ss, token, ','); x.sigma_mean = std::stod(token);
        std::getline(ss, token, ','); x.entropy = std::stod(token);
        std::getline(ss, token, ','); x.mean = std::stod(token);
        std::getline(ss, token, ','); x.nnz_ratio = std::stod(token);
        std::getline(ss, token, ','); x.n_gt_ratio = std::stod(token);
        std::getline(ss, token, ','); x.median_norm = std::stod(token);
        feats.push_back(x);
    }

    std::cout << "\nRanking switches for query: " << query << "\n";
    rank_switches(feats, model);
}
