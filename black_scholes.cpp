#include <iostream>
#include <cmath>
#include <string>
#include <array>
#include <numbers>
#include <algorithm>  // for std::max

enum class PayoffType
{
    Call = 1,
    Put = -1
};

class BlackScholes
{
public:
    // Constructor
    BlackScholes(double strike, double spot, double time_to_exp,
        PayoffType payoff_type, double rate, double div = 0.0)
        : strike_{ strike }, spot_{ spot }, time_to_exp_{ time_to_exp },
        payoff_type_{ payoff_type }, rate_{ rate }, div_{ div } {}

    // Functor operator: computes option value given volatility
    double operator()(double vol)
    {
        using std::exp;
        const int phi = static_cast<int>(payoff_type_);

        // If time to expiration is positive, use Black–Scholes formula
        if (time_to_exp_ > 0.0)
        {
            auto norm_args = compute_norm_args_(vol);
            double d1 = norm_args[0];
            double d2 = norm_args[1];

            auto norm_cdf = [](double x)
                {
                    return 0.5 * (1.0 + std::erf(x / std::numbers::sqrt2));
                };

            double nd1 = norm_cdf(phi * d1);
            double nd2 = norm_cdf(phi * d2);
            double disc_fctr = exp(-rate_ * time_to_exp_);

            return phi * (spot_ * exp(-div_ * time_to_exp_) * nd1 - strike_ * disc_fctr * nd2);
        }
        else
        {
            // At expiration, option value = intrinsic value
            return std::max(phi * (spot_ - strike_), 0.0);
        }
    }

private:
    std::array<double, 2> compute_norm_args_(double vol)
    {
        double d1 = (std::log(spot_ / strike_) +
            (rate_ - div_ + 0.5 * vol * vol) * time_to_exp_) /
            (vol * std::sqrt(time_to_exp_));
        double d2 = d1 - vol * std::sqrt(time_to_exp_);
        return { d1, d2 };
    }

    double strike_, spot_, time_to_exp_;
    PayoffType payoff_type_;
    double rate_, div_;
};

int main()
{
    using namespace std;

    double strike = 75.0;
    auto payoff_type = PayoffType::Call;
    double spot = 100.0;
    double rate = 0.05;
    double vol = 0.25;
    double time_to_exp = 0.0;
    double dividend = 0.0;

    // Example 1: Call option ITM
    BlackScholes call_option{ strike, spot, time_to_exp, payoff_type, rate, dividend };
    double call_price = call_option(vol);
    cout << "Call Price = " << call_price << endl;

    // OTM put with time remaining:
    time_to_exp = 0.25;
    dividend = 0.075;
    payoff_type = PayoffType::Put;

    // Example 2: Put option
    BlackScholes put_option{ strike, spot, time_to_exp, payoff_type, rate, dividend };
    double put_price = put_option(vol);
    cout << "Put Price = " << put_price << endl;

    return 0;
}
