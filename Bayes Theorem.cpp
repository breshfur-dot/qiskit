#include <iostream>
#include <stdexcept>


double bayesDirect(double p_b_given_a, double p_a, double p_b) {
    if (p_b <= 0.0) {
        throw std::invalid_argument("P(B) must be greater than 0.");
    }
    return (p_b_given_a * p_a) / p_b;
}

double bayesTotalProbability(double p_b_given_a, double p_a, double p_b_given_not_a) {
    double p_not_a = 1.0 -p_a;
    double p_b = (p_b_given_a * p_a) + (p_b_given_not_a * p_not_a);
    
    return bayesDirect(p_b_given_a, p_a, p_b);
}

int main() {
    double p_disease = 0.01;
    double p_pos_given_disease = 0.99;
    double p_pos_given_healthy = 0.05;

    double result = bayesTotalProbability(p_pos_given_disease, p_disease, p_pos_given_healthy);

    std::cout <<"Probability of having the disease given a positive test:"
              << result * 100.0 << "%" << std::endl;

    return 0;
}