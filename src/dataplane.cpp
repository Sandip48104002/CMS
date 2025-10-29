#include "../include/cms.h"
#include "../include/features.h"
#include <fstream>
#include <iostream>

int main() {
    const int N_SWITCH = 4, NUM_FLOWS = 100;
    const int CMS_d = 3, CMS_w = 128;

    std::ofstream f("data/features.csv");

    f << "SwitchID,Cmax/T,Sigma/Mean,Entropy,Mean,Nnz_ratio,N_gt_ratio,Median_norm\n";

    for(int s=0;s<N_SWITCH;s++){
        CMS cms(CMS_d, CMS_w);
        for(int flow=0; flow<NUM_FLOWS; ++flow)
            cms.update(flow, 1 + (rand()%10)); // smaller updates

        SketchFeatures feat = extract_features(cms);
        f << "S" << s+1 << "," << feat.cmax_T << "," << feat.sigma_mean << ","
          << feat.entropy << "," << feat.mean << "," << feat.nnz_ratio << ","
          << feat.n_gt_ratio << "," << feat.median_norm << "\n";
    }

    std::cout << "Generated ../data/features.csv ✅\n";
}
