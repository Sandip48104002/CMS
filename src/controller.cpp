#include "../include/controller.h"
#include <iostream>
#include <algorithm>

double compute_score(const SketchFeatures& f, const Model& m) {
    std::vector<double> x = {
        f.cmax_T, f.sigma_mean, f.entropy,
        f.mean, f.nnz_ratio, f.n_gt_ratio, f.median_norm
    };
    double s = m.bias;
    for(size_t i=0;i<m.weights.size();i++) s += m.weights[i]*x[i];
    return s;
}

void rank_switches(const std::vector<SketchFeatures>& feats,
                   const Model& model) {
    std::vector<std::pair<int,double>> scores;
    for(int i=0;i<(int)feats.size();i++)
        scores.push_back({i, compute_score(feats[i], model)});
    std::sort(scores.begin(), scores.end(),
              [](auto &a, auto &b){ return a.second > b.second; });

    std::cout << "Switch Ranking (highest score = best):\n";
    for (auto &p : scores) {
        int id = p.first;
        double s = p.second;
        std::cout << "Switch S" << id+1 << "  Score=" << s << "\n";
    }
}
