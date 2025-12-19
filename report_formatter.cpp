// implements methods to format and display reports to the console

#include "report_formatter.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>

std::string ReportFormatter::format_currency(double amount) const {
    // build a currency string with two decimal places
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << amount;
    return out.str();
}

void ReportFormatter::print_input_summary(const InvestmentAccount &acct) const {
    std::cout << "\n**********************************\n";
    std::cout << "********** Input Summary *********\n";
}

void ReportFormatter::print_yearly_report_no_deposits(
    const std::vector<std::tuple<int,double,double>> &report
) const {

    std::cout << "\n     Balance and Interest Without Monthly Deposits\n";
    std::cout << "============================================================\n";
    std::cout << "Year\tYear End Balance\tYear End Earned Interest\n";

    // loop through each year and display its results
    for (auto &entry : report) {
        int year;
        double balance, interest;
        std::tie(year, balance, interest) = entry;

        std::cout << year << "\t$" << format_currency(balance)
                  << "\t\t$" << format_currency(interest) << "\n";
    }
}

void ReportFormatter::print_yearly_report_with_deposits(
    const std::vector<std::tuple<int,double,double>> &report
) const {

    std::cout << "\n     Balance and Interest With Monthly Deposits\n";
    std::cout << "============================================================\n";
    std::cout << "Year\tYear End Balance\tYear End Earned Interest\n";

    for (auto &entry : report) {
        int year;
        double balance, interest;
        std::tie(year, balance, interest) = entry;

        std::cout << year << "\t$" << format_currency(balance)
                  << "\t\t$" << format_currency(interest) << "\n";
    }
}
