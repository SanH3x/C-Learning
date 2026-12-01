#include <iostream>
#include <Eigen/Dense>

int main() {
    Eigen::MatrixXd X(3, 2);
    X << 1, 1,
         1, 2,
         1, 3;

    Eigen::VectorXd y(3);
    y << 2, 4, 6;

    // Regressao linear via equacao normal: beta = (X^T X)^-1 X^T y
    Eigen::VectorXd beta = (X.transpose() * X).inverse() * X.transpose() * y;

    std::cout << "Coeficientes:\n" << beta << "\n";
    return 0;
}

