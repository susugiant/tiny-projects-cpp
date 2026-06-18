#include "../include/LinearRegression.hpp"
#include "../include/LinearSystem.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <random>

LinearRegression::LinearRegression() : modelTrained(false)
{
    coefficients = Vector(6);
}

DataPoint LinearRegression::ParseLine(const std::string& line)
{
    DataPoint point;
    std::stringstream ss(line);
    std::string token;

    std::getline(ss, token, ',');
    point.vendor = token;

    std::getline(ss, token, ',');
    point.model = token;

    std::getline(ss, token, ',');
    point.MYCT = std::stod(token);

    std::getline(ss, token, ',');
    point.MMIN = std::stod(token);

    std::getline(ss, token, ',');
    point.MMAX = std::stod(token);

    std::getline(ss, token, ',');
    point.CACH = std::stod(token);

    std::getline(ss, token, ',');
    point.CHMIN = std::stod(token);

    std::getline(ss, token, ',');
    point.CHMAX = std::stod(token);

    std::getline(ss, token, ',');
    point.PRP = std::stod(token);

    std::getline(ss, token, ',');
    point.ERP = std::stod(token);

    return point;
}

bool LinearRegression::LoadDataset(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return false;
    }

    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        try
        {
            dataset.push_back(ParseLine(line));
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error parsing dataset: " << e.what() << std::endl;
        }
    }
    file.close();

    std::cout << "Loaded " << dataset.size() << " data points" << std::endl;
    return dataset.size() > 0;
}

double LinearRegression::NormalizeValue(double value, double minVal, double maxVal)
{
    if (maxVal == minVal)
        return 0.0;
    return (value - minVal) / (maxVal - minVal);
}

double LinearRegression::DenormalizeValue(double value, double minVal, double maxVal) const
{
    return value * (maxVal - minVal) + minVal;
}

void LinearRegression::NormalizeFeatures(std::vector<DataPoint>& data)
{
    if (data.empty()) return;
    normParams.MYCT_min = data[0].MYCT;
    normParams.MYCT_max = data[0].MYCT;
    normParams.MMIN_min = data[0].MMIN;
    normParams.MMIN_max = data[0].MMIN;
    normParams.MMAX_min = data[0].MMAX;
    normParams.MMAX_max = data[0].MMAX;
    normParams.CACH_min = data[0].CACH;
    normParams.CACH_max = data[0].CACH;
    normParams.CHMIN_min = data[0].CHMIN;
    normParams.CHMIN_max = data[0].CHMIN;
    normParams.CHMAX_min = data[0].CHMAX;
    normParams.CHMAX_max = data[0].CHMAX;
    normParams.PRP_min = data[0].PRP;
    normParams.PRP_max = data[0].PRP;

    for (const auto& point : data)
    {
        normParams.MYCT_min = std::min(normParams.MYCT_min, point.MYCT);
        normParams.MYCT_max = std::max(normParams.MYCT_max, point.MYCT);
        normParams.MMIN_min = std::min(normParams.MMIN_min, point.MMIN);
        normParams.MMIN_max = std::max(normParams.MMIN_max, point.MMIN);
        normParams.MMAX_min = std::min(normParams.MMAX_min, point.MMAX);
        normParams.MMAX_max = std::max(normParams.MMAX_max, point.MMAX);
        normParams.CACH_min = std::min(normParams.CACH_min, point.CACH);
        normParams.CACH_max = std::max(normParams.CACH_max, point.CACH);
        normParams.CHMIN_min = std::min(normParams.CHMIN_min, point.CHMIN);
        normParams.CHMIN_max = std::max(normParams.CHMIN_max, point.CHMIN);
        normParams.CHMAX_min = std::min(normParams.CHMAX_min, point.CHMAX);
        normParams.CHMAX_max = std::max(normParams.CHMAX_max, point.CHMAX);
        normParams.PRP_min = std::min(normParams.PRP_min, point.PRP);
        normParams.PRP_max = std::max(normParams.PRP_max, point.PRP);
    }

    for (auto& point : data)
    {
        point.MYCT = NormalizeValue(point.MYCT, normParams.MYCT_min, normParams.MYCT_max);
        point.MMIN = NormalizeValue(point.MMIN, normParams.MMIN_min, normParams.MMIN_max);
        point.MMAX = NormalizeValue(point.MMAX, normParams.MMAX_min, normParams.MMAX_max);
        point.CACH = NormalizeValue(point.CACH, normParams.CACH_min, normParams.CACH_max);
        point.CHMIN = NormalizeValue(point.CHMIN, normParams.CHMIN_min, normParams.CHMIN_max);
        point.CHMAX = NormalizeValue(point.CHMAX, normParams.CHMAX_min, normParams.CHMAX_max);
        point.PRP = NormalizeValue(point.PRP, normParams.PRP_min, normParams.PRP_max);
    }
}

void LinearRegression::SplitDataset(double trainRatio, std::vector<DataPoint>& trainSet, std::vector<DataPoint>& testSet)
{
    std::vector<DataPoint> shuffledData = dataset;
    std::mt19937 rng(42);
    std::shuffle(shuffledData.begin(), shuffledData.end(), rng);
    size_t trainSize = static_cast<size_t>(shuffledData.size() * trainRatio);
    trainSet.clear();
    testSet.clear();
    for (size_t i = 0; i < shuffledData.size(); i++)
    {
        if (i < trainSize)
        {
            trainSet.push_back(shuffledData[i]);
        }
        else
        {
            testSet.push_back(shuffledData[i]);
        }
    }
    std::cout << "Training set size: " << trainSet.size() << std::endl;
    std::cout << "Testing set size: " << testSet.size() << std::endl;
    NormalizeFeatures(trainSet);
    for (auto& point : testSet)
    {
        point.MYCT = NormalizeValue(point.MYCT, normParams.MYCT_min, normParams.MYCT_max);
        point.MMIN = NormalizeValue(point.MMIN, normParams.MMIN_min, normParams.MMIN_max);
        point.MMAX = NormalizeValue(point.MMAX, normParams.MMAX_min, normParams.MMAX_max);
        point.CACH = NormalizeValue(point.CACH, normParams.CACH_min, normParams.CACH_max);
        point.CHMIN = NormalizeValue(point.CHMIN, normParams.CHMIN_min, normParams.CHMIN_max);
        point.CHMAX = NormalizeValue(point.CHMAX, normParams.CHMAX_min, normParams.CHMAX_max);
        point.PRP = NormalizeValue(point.PRP, normParams.PRP_min, normParams.PRP_max);
    }
}

void LinearRegression::Train(const std::vector<DataPoint>& trainSet)
{
    int m = trainSet.size();
    int n = 6;
    Matrix A(m, n);
    Vector b(m);

    for (int i = 0; i < m; i++)
    {
        A(i + 1, 1) = trainSet[i].MYCT;
        A(i + 1, 2) = trainSet[i].MMIN;
        A(i + 1, 3) = trainSet[i].MMAX;
        A(i + 1, 4) = trainSet[i].CACH;
        A(i + 1, 5) = trainSet[i].CHMIN;
        A(i + 1, 6) = trainSet[i].CHMAX;
        b(i + 1) = trainSet[i].PRP;
    }
    LinearSystem system(A, b);
    coefficients = system.Solve();
    modelTrained = true;
    std::cout << "Model trained successfully" << std::endl;
    PrintModel();
}

double LinearRegression::Predict(const DataPoint& point) const
{
    if (!modelTrained)
    {
        throw std::runtime_error("Model not trained yet");
    }
    double prediction = 0.0;
    prediction += coefficients(1) * point.MYCT;
    prediction += coefficients(2) * point.MMIN;
    prediction += coefficients(3) * point.MMAX;
    prediction += coefficients(4) * point.CACH;
    prediction += coefficients(5) * point.CHMIN;
    prediction += coefficients(6) * point.CHMAX;
    prediction = DenormalizeValue(prediction, normParams.PRP_min, normParams.PRP_max);
    return prediction;
}

double LinearRegression::Evaluate(const std::vector<DataPoint>& testSet)
{
    if (!modelTrained)
    {
        throw std::runtime_error("Model not trained yet");
    }

    double sumSquaredError = 0.0;
    int count = 0;

    std::cout << "\n=== Evaluation Results ===" << std::endl;
    std::cout << std::setw(12) << "Actual" << std::setw(12) << "Predicted"
              << std::setw(12) << "Error" << std::endl;
    std::cout << std::string(36, '-') << std::endl;

    for (const auto& point : testSet)
    {
        double prediction = Predict(point);
        // PRP in the test set is normalized, so convert it back before computing RMSE.
        double actual = DenormalizeValue(point.PRP, normParams.PRP_min, normParams.PRP_max);
        double error = actual - prediction;
        double squaredError = error * error;

        sumSquaredError += squaredError;
        count++;

        if (count <= 10)
        {
            std::cout << std::setw(12) << std::fixed << std::setprecision(2) << actual
                      << std::setw(12) << prediction
                      << std::setw(12) << error << std::endl;
        }
    }

    if (count > 10)
    {
        std::cout << "  ... (" << (count - 10) << " more samples)" << std::endl;
    }

    double rmse = std::sqrt(sumSquaredError / count);

    std::cout << std::string(36, '-') << std::endl;
    std::cout << "Root Mean Squared Error (RMSE): " << std::fixed << std::setprecision(4) << rmse << std::endl;

    return rmse;
}

Vector LinearRegression::GetCoefficients() const
{
    return coefficients;
}

void LinearRegression::PrintModel() const
{
    std::cout << "\n=== Linear Regression Model ===" << std::endl;
    std::cout << "(Trained on normalized features [0,1])" << std::endl;
    std::cout << "\nNormalized Model:" << std::endl;
    std::cout << "PRP_norm = ";
    std::cout << std::fixed << std::setprecision(6) << coefficients(1) << " * MYCT_norm + ";
    std::cout << std::fixed << std::setprecision(6) << coefficients(2) << " * MMIN_norm + ";
    std::cout << std::fixed << std::setprecision(6) << coefficients(3) << " * MMAX_norm + ";
    std::cout << std::fixed << std::setprecision(6) << coefficients(4) << " * CACH_norm + ";
    std::cout << std::fixed << std::setprecision(6) << coefficients(5) << " * CHMIN_norm + ";
    std::cout << std::fixed << std::setprecision(6) << coefficients(6) << " * CHMAX_norm" << std::endl;

    std::cout << "\nNormalization Ranges:" << std::endl;
    std::cout << "MYCT:  [" << normParams.MYCT_min << ", " << normParams.MYCT_max << "]" << std::endl;
    std::cout << "MMIN:  [" << normParams.MMIN_min << ", " << normParams.MMIN_max << "]" << std::endl;
    std::cout << "MMAX:  [" << normParams.MMAX_min << ", " << normParams.MMAX_max << "]" << std::endl;
    std::cout << "CACH:  [" << normParams.CACH_min << ", " << normParams.CACH_max << "]" << std::endl;
    std::cout << "CHMIN: [" << normParams.CHMIN_min << ", " << normParams.CHMIN_max << "]" << std::endl;
    std::cout << "CHMAX: [" << normParams.CHMAX_min << ", " << normParams.CHMAX_max << "]" << std::endl;
    std::cout << "PRP:   [" << normParams.PRP_min << ", " << normParams.PRP_max << "]" << std::endl;
}

int LinearRegression::GetDatasetSize() const
{
    return dataset.size();
}
