#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <random>
#include <vector>

struct Bar {
    double open, close;
};

struct Strategy {
    virtual int target(const std::vector<Bar>&bars, std::size_t t) = 0;
    virtual ~Strategy() = default;
};

struct MovingAverageCross : Strategy {
    std:: size_t fast, slow;
    MovingAverageCross(std::size_t f, std::size_t s) : fast(f), slow(s) {} 

    double avg(const std::vector<Bar>& b, std::size_t t, std::size_t n) {
        double sum = 0;
        for (std::size_t i = t + 1 - n; i <= t; i++) sum += b[i].close;
        return sum / n;
    }
    int target(const std::vector<Bar>& bars, std::size_t t) override {
        if (t + 1 < slow) return 0;
        return avg(bars, t, fast) > avg(bars, t, slow) ? 1:0;
    }
};

struct Result {
    std::vector<double> equity;
    int trades = 0;
};

Result backtest(const std::vector<Bar>& bars, Strategy& strat,
                double start_cash, double fee) {

    Result r;
    double cash = start_cash;
    double shares = 0;
    int pending = 0;

    for (std::size_t t = 0; t < bars.size(); t++) {
        int position = shares > 0 ? 1 : 0;
        if (pending == 1 && position == 0) {
            shares = std::floor(cash / (bars[t].open * (1 + fee)));
            cash -= shares * bars[t].open * (1 + fee);
            r.trades++;
        } else if (pending == 0 && position ==1) {
            cash += shares * bars[t].open * (1 - fee);
            shares = 0;
            r.trades++;
        }
        r.equity.push_back(cash + shares * bars[t].close);
        pending = strat.target(bars, t);
    }       
    return r;
}

int main() {
    std::mt19937 gen(1);
    std::normal_distribution<double> ret(0.0003, 0.01);
    std::vector<Bar> bars;
    double price = 100;
    for (int i = 0; i < 1000; i++) {
        double open = price;
        price = open * std::exp(ret(gen));
        bars.push_back({open, price});
    }

    MovingAverageCross strat(10, 30);
    Result r = backtest(bars, strat, 10000.0, 0.001);

    const auto& eq = r.equity;
    double total = eq.back() / eq.front() - 1;
    double buy_hold = bars.back().close / bars.front().open - 1;

    double peak = eq[0], max_dd = 0;
    std::vector<double> rets;
    for (std::size_t i = 1; i < eq.size(); i++) {
        rets.push_back(eq[i] / eq[i - 1] - 1);
        peak = std::max(peak, eq[i]);
        max_dd = std::max(max_dd, (peak - eq[i]) / peak);
    }
    double mean = 0, var = 0;
    for (double x : rets) mean += x;
    mean /= rets.size();
    for (double x : rets) var += (x - mean) * (x - mean);
    double sd = std::sqrt(var / rets.size());
    double sharpe = sd > 0? mean / sd * std::sqrt(252.0) : 0;

    std::printf("Strategy rendement; %6.2f%%\n", total * 100);
    std::printf("Buy & hold:         %6.2f%%\n", buy_hold * 100);
    std::printf("Max drawdown:       %6.2f%%\n", max_dd * 100);
    std::printf("Sharpe (jaarlijks): %6.2f\n", sharpe);
    std::printf("Number of trades:   %d\n", r.trades);
}