#include "../include/features.h"
#include <cmath>
#include <algorithm>

static double median(std::vector<uint64_t> v) {
    if(v.empty()) return 0;
    size_t n=v.size();
    std::nth_element(v.begin(), v.begin()+n/2, v.end());
    return v[n/2];
}

double compute_entropy(const std::vector<double>& vals) {
    double sum=0; for(double v: vals) sum+=v;
    if(sum==0) return 0;
    double H=0;
    for(double v: vals) if(v>0){ double p=v/sum; H -= p*log(p); }
    return H / log(std::max(2.0, (double)vals.size()));
}

SketchFeatures extract_features(const CMS& cms) {
    std::vector<uint64_t> vals;
    for(auto &row: cms.table)
        vals.insert(vals.end(), row.begin(), row.end());
    double T=0; for(auto v: vals) T+=v;
    double mean=T/(vals.size()+1e-9);
    double sd=0; for(auto v: vals) sd += (v-mean)*(v-mean);
    sd=sqrt(sd/(vals.size()+1e-9));
    double cmax=*std::max_element(vals.begin(), vals.end());
    double med=median(vals);
    int nnz=0, ngt=0;
    double theta=mean*1.5;
    for(auto v: vals){ if(v>0) nnz++; if(v>theta) ngt++; }
    std::vector<double> dvals(vals.begin(), vals.end());
    double ent=compute_entropy(dvals);

    SketchFeatures f;
    f.cmax_T = (T>0)? cmax/T : 0;
    f.sigma_mean = (mean>0)? sd/mean : 0;
    f.entropy = ent;
    f.mean = mean;
    f.nnz_ratio = (double)nnz/vals.size();
    f.n_gt_ratio = (double)ngt/vals.size();
    f.median_norm = med/(mean+1e-9);
    return f;
}
