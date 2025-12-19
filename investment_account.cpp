// implements the financial logic for computing investment growth

#include "investment_account.h"
#include <stdexcept>

InvestmentAccount::InvestmentAccount(int years, double initialAmount,
                                     double monthlyDeposit, double annualInterest) {
    m_years = years;
    m_initialAmount = initialAmount;
    m_monthlyDeposit = monthlyDeposit;
    m_annualInterestPercent = annualInterest;
}

void InvestmentAccount::validate() const {
    // ensure all required values are within reasonable ranges
    if (m_initialAmount < 0) throw std::invalid_argument("Initial amount cannot be negative.");
    if (m_monthlyDeposit < 0) throw std::invalid_argument("Monthly deposit cannot be negative.");
    if (m_annualInterestPercent < 0) throw std::invalid_argument("Interest rate cannot be negative.");
    if (m_years <= 0) throw std::invalid_argument("Years must be greater than zero.");
}

int InvestmentAccount::total_months() const {
    return m_years * 12;
}

double InvestmentAccount::monthly_interest_rate() const {
    // convert annual percentage rate to decimal and divide by 12
    return (m_annualInterestPercent / 100.0) / 12.0;
}

std::vector<std::tuple<int,double,double>>
InvestmentAccount::calculate_year_end_report_without_deposits() const {

    std::vector<std::tuple<int,double,double>> results;
    double balance = m_initialAmount;
    double monthlyRate = monthly_interest_rate();

    // loop over each year, applying interest monthly
    for (int year = 1; year <= m_years; ++year) {
        double yearInterest = 0;

        for (int month = 1; month <= 12; ++month) {
            double interest = balance * monthlyRate;
            yearInterest += interest;
            balance += interest;
        }

        // store: year #, ending balance, interest earned.
        results.push_back({year, balance, yearInterest});
    }

    return results;
}

std::vector<std::tuple<int,double,double>>
InvestmentAccount::calculate_year_end_report_with_deposits() const {

    std::vector<std::tuple<int,double,double>> results;
    double balance = m_initialAmount;
    double monthlyRate = monthly_interest_rate();

    // loop over each year, applying deposits and then interest monthly
    for (int year = 1; year <= m_years; ++year) {
        double yearInterest = 0;

        for (int month = 1; month <= 12; ++month) {
            balance += m_monthlyDeposit;        // add deposit first
            double interest = balance * monthlyRate;
            yearInterest += interest;
            balance += interest;
        }

        results.push_back({year, balance, yearInterest});
    }

    return results;
}
