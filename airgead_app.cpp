// implements the AirgeadApp class that drives the program

#include "airgead_app.h"
#include <iostream>
#include <limits>

AirgeadApp::AirgeadApp() {
    // formatter is created once and reused
    m_formatter = std::make_unique<ReportFormatter>();
}

void AirgeadApp::gather_user_inputs() {
    double initialAmount, monthlyDeposit, annualInterest;
    int years;

    // loop until valid user input is received
    while (true) {
        try {
            std::cout << "**********************************\n";
            std::cout << "********** Data Input ************\n";

            std::cout << "Initial Investment Amount: ";
            std::cin >> initialAmount;

            std::cout << "Monthly Deposit: ";
            std::cin >> monthlyDeposit;

            std::cout << "Annual Interest (%): ";
            std::cin >> annualInterest;

            std::cout << "Number of years: ";
            std::cin >> years;

            // make the account object with provided inputs
            m_account = std::make_unique<InvestmentAccount>(
                years, initialAmount, monthlyDeposit, annualInterest
            );

            // validate using the account's built-in rules
            m_account->validate();
            break;  // exit loop if inputs are valid
        }
        catch (const std::exception &ex) {
            // display validation error and allow user to try again
            std::cout << "\nInvalid input: " << ex.what() << "\nPlease try again.\n\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

void AirgeadApp::run() {
    char choice = 'y';

    while (choice == 'y' || choice == 'Y') {

        // get user inputs to configure the investment
        gather_user_inputs();

        std::cout << "Press ENTER to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();

        // print the user entered inputs
        m_formatter->print_input_summary(*m_account);

        // display the report without deposits
        auto reportNoDeps = m_account->calculate_year_end_report_without_deposits();
        m_formatter->print_yearly_report_no_deposits(reportNoDeps);

        // display the report with monthly deposits
        auto reportDeps = m_account->calculate_year_end_report_with_deposits();
        m_formatter->print_yearly_report_with_deposits(reportDeps);

        // ask whether the user wants to run again
        std::cout << "\nRun again? (y/n): ";
        std::cin >> choice;
    }

    std::cout << "\nThank you for using Airgead Banking!\n";
}
