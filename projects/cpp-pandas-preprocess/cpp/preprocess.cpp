#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace py = pybind11;

static double quantile_linear(std::vector<double>& values, double q) {
    if (values.empty()) throw std::invalid_argument("array must contain at least one row");
    const double pos = q * static_cast<double>(values.size() - 1);
    const std::size_t lo = static_cast<std::size_t>(std::floor(pos));
    const std::size_t hi = static_cast<std::size_t>(std::ceil(pos));
    std::nth_element(values.begin(), values.begin() + lo, values.end());
    const double a = values[lo];
    if (lo == hi) return a;
    std::nth_element(values.begin(), values.begin() + hi, values.end());
    return a + (values[hi] - a) * (pos - static_cast<double>(lo));
}

py::array_t<double> preprocess(py::array_t<double, py::array::c_style | py::array::forcecast> input,
                               double lower_q = 0.01, double upper_q = 0.99) {
    if (input.ndim() != 2) throw std::invalid_argument("input must be a 2D float64 array");
    if (!(0.0 <= lower_q && lower_q < upper_q && upper_q <= 1.0))
        throw std::invalid_argument("quantiles must satisfy 0 <= lower_q < upper_q <= 1");

    const auto rows = static_cast<std::size_t>(input.shape(0));
    const auto cols = static_cast<std::size_t>(input.shape(1));
    if (rows == 0 || cols == 0) throw std::invalid_argument("input must not be empty");

    auto result = py::array_t<double>({rows, cols});
    auto in = input.unchecked<2>();
    auto out = result.mutable_unchecked<2>();
    std::vector<double> column(rows);
    std::vector<double> clipped(rows);

    for (std::size_t c = 0; c < cols; ++c) {
        for (std::size_t r = 0; r < rows; ++r) {
            const double x = in(r, c);
            if (!std::isfinite(x)) throw std::invalid_argument("input contains NaN or infinity");
            column[r] = x;
        }
        auto work = column;
        const double low = quantile_linear(work, lower_q);
        work = column;
        const double high = quantile_linear(work, upper_q);
        double min_value = std::numeric_limits<double>::infinity();
        double max_value = -std::numeric_limits<double>::infinity();
        for (std::size_t r = 0; r < rows; ++r) {
            clipped[r] = std::min(high, std::max(low, column[r]));
            min_value = std::min(min_value, clipped[r]);
            max_value = std::max(max_value, clipped[r]);
        }
        const double span = max_value - min_value;
        for (std::size_t r = 0; r < rows; ++r)
            out(r, c) = (span == 0.0) ? 0.0 : (clipped[r] - min_value) / span;
    }
    return result;
}

PYBIND11_MODULE(cpp_preprocess, m) {
    m.doc() = "Column-wise quantile clipping and min-max normalization.";
    m.def("preprocess", &preprocess, py::arg("input"), py::arg("lower_q") = 0.01,
          py::arg("upper_q") = 0.99,
          "Clip each column to linear-interpolated quantiles and normalize to [0, 1].");
}
