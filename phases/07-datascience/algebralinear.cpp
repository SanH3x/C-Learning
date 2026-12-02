// Usar seguinte comando para compilar esse arquivo com Eigen: g++ -std=c++17 -O2 -I include/eigen-5.0.0 algebralinear.cpp -o alglinear.exe
#include <Eigen/Dense>
#include <iostream>

int main() {
    Eigen::MatrixXd X(3, 2);
    X << 1, 7,
         3, 2,
         6, 3;

    Eigen::VectorXd y(3);
    y << 2, 5, 6;

    // Regressao linear via equacao normal: beta = (X^T X)^-1 X^T y
    Eigen::VectorXd beta = (X.transpose() * X).inverse() * X.transpose() * y;

    std::cout << "Coeficientes:\n" << beta << "\n";
    return 0;
}
