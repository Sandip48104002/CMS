#pragma once
#include "features.h"
#include "learning.h"
#include <vector>

double compute_score(const SketchFeatures& feat, const Model& model);
void rank_switches(const std::vector<SketchFeatures>& feats,
                   const Model& model);
