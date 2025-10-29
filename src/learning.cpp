#include "../include/learning.h"
#include <fstream>
#include <iostream>
#include <cmath>      // ✅ Added
#include <sstream>    // ✅ Added

Model train_model(const std::vector<std::vector<double>>& X,
                  const std::vector<double>& y) {
    int n=X.size(), m=X[0].size();
    std::vector<std::vector<double>> A(m+1, std::vector<double>(m+1,0));
    std::vector<double> b(m+1,0);
    for(int i=0;i<n;i++){
        std::vector<double> f=X[i];
        f.push_back(1.0);
        for(int j=0;j<=m;j++){
            b[j]+=f[j]*y[i];
            for(int k=0;k<=m;k++) A[j][k]+=f[j]*f[k];
        }
    }
    for(int i=0;i<=m;i++){
        int piv=i;
        for(int j=i+1;j<=m;j++) if(fabs(A[j][i])>fabs(A[piv][i])) piv=j;
        std::swap(A[i],A[piv]); std::swap(b[i],b[piv]);
        double diag=A[i][i]; if(fabs(diag)<1e-12) diag=1e-12;
        for(int j=i;j<=m;j++) A[i][j]/=diag;
        b[i]/=diag;
        for(int r=0;r<=m;r++) if(r!=i){
            double fct=A[r][i];
            for(int j=i;j<=m;j++) A[r][j]-=fct*A[i][j];
            b[r]-=fct*b[i];
        }
    }
    Model model;
    model.weights.assign(b.begin(), b.begin()+m);
    model.bias = b[m];
    return model;
}

void save_model(const Model& model, const std::string& filename) {
    std::ofstream f(filename);
    for(double w: model.weights) f << w << ",";
    f << model.bias << "\n";
}

Model load_model(const std::string& filename) {
    std::ifstream f(filename);
    if(!f.is_open()) {
        std::cerr << "Error: could not open model file " << filename << "\n";
        exit(1);
    }
    Model m;
    std::string line;
    getline(f, line);
    std::stringstream ss(line);
    std::string val;
    while (std::getline(ss, val, ',')) {
        if (!val.empty()) m.weights.push_back(std::stod(val));
    }
    if (m.weights.empty()) {
        std::cerr << "Error: model file " << filename << " is empty or corrupted\n";
        exit(1);
    }
    m.bias = m.weights.back();
    m.weights.pop_back();
    return m;
}

