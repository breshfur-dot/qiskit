#include <cmath>
#include <complex>
#include <cstdio>
#include <random>
#include <vector>

using cd = std::complex<double>;

int main() {
    const std::size_t n = 3;
    const std::size_t dim = std::size_t{1} << n;
    const int burn_in = 1000;
    const int n_samples = 100000;

    std::mt19937 gen(42);
    std::uniform_real_distribution<double> uni(0.0, 1.0);

    std::vector<cd> sv(dim, 0.0);
    sv[0] = sv[dim - 1] = 1.0 / std::sqrt(2.0);
    
    std::vector<std::size_t>nonzero;
    for (std::size_t i = 0; i<dim; i++)
        if (std::abs(sv[i]) > 1e-12) nonzero.push_back(i);
    std::uniform_int_distribution<std::size_t> pick(0, nonzero.size() - 1);

    auto prob = [&](std::size_t i) { return std::norm(sv[i]); };
    
    std::size_t state = nonzero[0];
    std::vector<int> counts(dim, 0);

    for (int step = 0; step < burn_in + n_samples; step++){
        std::size_t proposal = nonzero[pick(gen)];

        double ratio = prob(proposal) / prob(state);
        if (uni(gen) < ratio) state = proposal;

        if (step >= burn_in) counts[state]++;
    }
    std::printf("toestand gemeten exact\n");
    for (std::size_t i = 0; i < dim; i++)
        std::printf("%zu        %.4f    %.4f\n", i,
                    double(counts[i]) / n_samples, prob(i));
}