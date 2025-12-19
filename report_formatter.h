// declares the ReportFormatter class used to format and display output tables.

#ifndef REPORT_FORMATTER_H_
#define REPORT_FORMATTER_H_

#include <string>
#include <vector>
#include <tuple>
#include "investment_account.h"

class ReportFormatter {
public:
    // converts a number into a formatted currency string
    std::string format_currency(double amount) const;

    // displays summary heading before showing further output
    void print_input_summary(const InvestmentAccount &acct) const;

    // prints the yearly report without deposits
    void print_yearly_report_no_deposits(
        const std::vector<std::tuple<int,double,double>> &report
    ) const;

    // prints the yearly report with deposits included
    void print_yearly_report_with_deposits(
        const std::vector<std::tuple<int,double,double>> &report
    ) const;
};

#endif
