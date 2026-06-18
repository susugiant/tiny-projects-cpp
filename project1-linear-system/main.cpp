#include <iostream>
#include <iomanip>
#include "include/Vector.hpp"
#include "include/Matrix.hpp"
#include "include/LinearSystem.hpp"
#include "include/PosSymLinSystem.hpp"
#include "include/LinearRegression.hpp"

using namespace std;

void DemoBasicOperations();
void DemoLinearSystems();
void DemoSymmetricSystems();
void DemoRectangularSystems();
void DemoCPUPerformancePrediction();

int main() {
    cout << "Project 1: Linear System Solver" << endl;

    DemoBasicOperations();
    DemoLinearSystems();
    DemoSymmetricSystems();
    DemoRectangularSystems();
    DemoCPUPerformancePrediction();

    return 0;
}

void DemoBasicOperations()
{
    cout << "\n=== Part 1: Vector and Matrix Operations ===" << endl;

    Vector v1(3);
    v1(1) = 1.0;  v1(2) = 2.0;  v1(3) = 3.0;
    Vector v2(3);
    v2(1) = 4.0;  v2(2) = 5.0;  v2(3) = 6.0;

    cout << "v1: ";
    v1.Print();
    cout << "v2: ";
    v2.Print();
    cout << "v1 + v2: ";
    (v1 + v2).Print();
    cout << "v1 · v2 = " << (v1 * v2) << endl;

    Matrix A(3, 3);
    A(1, 1) = 2.0;  A(1, 2) = 1.0;  A(1, 3) = 0.0;
    A(2, 1) = 1.0;  A(2, 2) = 3.0;  A(2, 3) = 1.0;
    A(3, 1) = 0.0;  A(3, 2) = 1.0;  A(3, 3) = 2.0;

    cout << "\nMatrix A:" << endl;
    A.Print();
    cout << "det(A) = " << A.Determinant() << endl;
}

void DemoLinearSystems()
{
    cout << "\n=== Part 2: Linear System Solving ===" << endl;

    Matrix A(3, 3);
    A(1, 1) = 2.0;  A(1, 2) = 1.0;  A(1, 3) = 0.0;
    A(2, 1) = 1.0;  A(2, 2) = 3.0;  A(2, 3) = 1.0;
    A(3, 1) = 0.0;  A(3, 2) = 1.0;  A(3, 3) = 2.0;

    Vector b(3);
    b(1) = 5.0;  b(2) = 6.0;  b(3) = 4.0;

    cout << "Solving: Ax = b" << endl;
    LinearSystem system(A, b);

    try
    {
        Vector x = system.Solve();
        cout << "Solution x:" << endl;
        x.Print();

        cout << "\nVerification: A*x =" << endl;
        (A * x).Print();
        cout << "Expected b:" << endl;
        b.Print();
    }
    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
    }
}

void DemoSymmetricSystems()
{
    cout << "\n=== Part 3: Symmetric Positive Definite Systems ===" << endl;

    Matrix A(3, 3);
    A(1, 1) = 4.0;  A(1, 2) = 1.0;  A(1, 3) = 0.0;
    A(2, 1) = 1.0;  A(2, 2) = 3.0;  A(2, 3) = 0.5;
    A(3, 1) = 0.0;  A(3, 2) = 0.5;  A(3, 3) = 2.0;

    Vector b(3);
    b(1) = 5.0;  b(2) = 6.0;  b(3) = 4.0;

    cout << "Creating symmetric positive definite system..." << endl;
    cout << "Matrix A:" << endl;
    A.Print();

    try
    {
        PosSymLinSystem symSystem(A, b);
        cout << "\nSolving using Conjugate Gradient method..." << endl;
        Vector x = symSystem.Solve();

        cout << "Solution x:" << endl;
        x.Print();

        cout << "\nVerification: A*x =" << endl;
        (A * x).Print();
    }
    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
    }
}

void DemoRectangularSystems()
{
    cout << "\n=== Part 4: Rectangular (Over-determined) Systems ===" << endl;

    Matrix A(5, 2);
    A(1, 1) = 1.0;  A(1, 2) = 1.0;
    A(2, 1) = 2.0;  A(2, 2) = 1.0;
    A(3, 1) = 1.0;  A(3, 2) = 2.0;
    A(4, 1) = 3.0;  A(4, 2) = 1.0;
    A(5, 1) = 2.0;  A(5, 2) = 2.0;

    Vector b(5);
    b(1) = 2.0;  b(2) = 3.0;  b(3) = 3.0;  b(4) = 4.0;  b(5) = 4.0;

    cout << "Over-determined system: 5 equations, 2 unknowns" << endl;
    cout << "Matrix A (5x2):" << endl;
    A.Print();
    cout << "Vector b:" << endl;
    b.Print();

    try
    {
        LinearSystem system(A, b);
        cout << "\nSolving using Least Squares (Moore-Penrose inverse)..." << endl;
        Vector x = system.Solve();

        cout << "Solution x:" << endl;
        x.Print();

        cout << "\nApproximation: A*x =" << endl;
        (A * x).Print();
    }
    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
    }
}

void DemoCPUPerformancePrediction()
{
    cout << "\n=== Part B: CPU Performance Prediction ===" << endl;

    LinearRegression regressor;

    cout << "\nLoading dataset from data/machine.data" << endl;
    if (!regressor.LoadDataset("data/machine.data"))
    {
        cerr << "Failed to load dataset" << endl;
        return;
    }

    cout << "\nSplitting dataset (80% training, 20% testing)..." << endl;
    vector<DataPoint> trainSet, testSet;
    regressor.SplitDataset(0.8, trainSet, testSet);

    cout << "\nTraining linear regression model..." << endl;
    regressor.Train(trainSet);

    cout << "\nEvaluating on test set..." << endl;
    double rmse = regressor.Evaluate(testSet);

    cout << "\n=== Summary ===" << endl;
    cout << "Dataset size: " << regressor.GetDatasetSize() << endl;
    cout << "Training samples: " << trainSet.size() << endl;
    cout << "Testing samples: " << testSet.size() << endl;
    cout << "RMSE on test set: " << fixed << setprecision(4) << rmse << endl;
}
