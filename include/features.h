#pragma once
#include "cms.h"
#include <vector>

struct SketchFeatures {
    double cmax_T;
    double sigma_mean;
    double entropy;
    double mean;
    double nnz_ratio;
    double n_gt_ratio;
    double median_norm;
};

SketchFeatures extract_features(const CMS& cms);
double compute_entropy(const std::vector<double>& vals);
