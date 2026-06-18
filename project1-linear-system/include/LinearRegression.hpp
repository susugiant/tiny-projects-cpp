#ifndef LINEAR_REGRESSION_HPP
#define LINEAR_REGRESSION_HPP

#include <iostream>
#include <string>
#include <vector>

#include "Matrix.hpp"
#include "Vector.hpp"

struct DataPoint {
  std::string vendor;
  std::string model;
  double MYCT;
  double MMIN;
  double MMAX;
  double CACH;
  double CHMIN;
  double CHMAX;
  double PRP;
  double ERP;
};

class LinearRegression {
 private:
  std::vector<DataPoint> dataset;
  Vector coefficients;
  bool modelTrained;

 public:
  LinearRegression();
  bool LoadDataset(const std::string& filename);

  void SplitDataset(double trainRatio, std::vector<DataPoint>& trainSet, std::vector<DataPoint>& testSet);
  void Train(const std::vector<DataPoint>& trainSet);
  double Evaluate(const std::vector<DataPoint>& testSet);

  double Predict(const DataPoint& point) const;

  Vector GetCoefficients() const;

  void PrintModel() const;

  int GetDatasetSize() const;

 private:
  DataPoint ParseLine(const std::string& line);
  void NormalizeFeatures(std::vector<DataPoint>& data);

  struct NormParams {
    double MYCT_min, MYCT_max;
    double MMIN_min, MMIN_max;
    double MMAX_min, MMAX_max;
    double CACH_min, CACH_max;
    double CHMIN_min, CHMIN_max;
    double CHMAX_min, CHMAX_max;
    double PRP_min, PRP_max;
  } normParams;

  double NormalizeValue(double value, double minVal, double maxVal);
  double DenormalizeValue(double value, double minVal, double maxVal) const;
};

#endif
