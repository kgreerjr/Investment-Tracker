// defines the InvestmentAccount class that performs all financial calculations

#ifndef INVESTMENT_ACCOUNT_H_
#define INVESTMENT_ACCOUNT_H_

#include <vector>
#include <tuple>

class InvestmentAccount {
private:
    double m_initialAmount;             // starting amount of the investment
    double m_monthlyDeposit;            // amount deposited each month
    double m_annualInterestPercent;     // annual interest rate as a percentage
    int m_years;                        // number of years for the investment

public:
    // constructor initializes the investment properties
    InvestmentAccount(int years, double initialAmount,
                      double monthlyDeposit, double annualInterest);

    // total number of months in the investment
    int total_months() const;

    // converts annual interest rate to monthly interest rate
    double monthly_interest_rate() const;

    // validates that inputs are logical and non-negative
    void validate() const;

    // calculates yearly balances assuming no monthly deposits
    std::vector<std::tuple<int,double,double>>
    calculate_year_end_report_without_deposits() const;

    // calculates yearly balances assuming monthly deposits
    std::vector<std::tuple<int,double,double>>
    calculate_year_end_report_with_deposits() const;
};

#endif
