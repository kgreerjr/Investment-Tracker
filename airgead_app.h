// declare the AirgeadApp class

#ifndef AIRGEAD_APP_H_
#define AIRGEAD_APP_H_

#include <memory>
#include "investment_account.h"
#include "report_formatter.h"

class AirgeadApp {
private:
    // the investment model object containing all financial data
    std::unique_ptr<InvestmentAccount> m_account;

    // responsible for formatting and displaying program output
    std::unique_ptr<ReportFormatter> m_formatter;

    // prompts the user for input and constructs an InvestmentAccount
    void gather_user_inputs();

public:
    // constructor creates the formatter
    AirgeadApp();

    // runs the full program workflow
    void run();
};

#endif
