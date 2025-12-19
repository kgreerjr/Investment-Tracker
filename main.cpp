// main loop, minimal so everything is ran in AirgeadApp

#include <iostream>
#include "airgead_app.h"

int main() {
    try {
        // create and run the main application driver
        AirgeadApp app;
        app.run();
    } catch (const std::exception &ex) {
        // if there are any unexpected errors
        std::cerr << "Unexpected error: " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}
