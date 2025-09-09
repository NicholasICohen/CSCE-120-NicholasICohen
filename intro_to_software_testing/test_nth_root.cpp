#include <iostream>
#include <cmath>
#include "./nth_root.h"
#include "test_helpers.h"

int main() {
    {   // MINIMUM REQUIREMENT (for this lab)
        // just call the function with various values of n and x
        //nth_root(2, 1);
        //nth_root(0, 1);
        //nth_root(1, 1);
    }

    try{   // TRY HARD
        // report the value
        double actual = 0;
        bool pass = true;

        EXPECT_NO_THROW(
        actual = nth_root(2, 1);
        std::cout << "nth_root(2, 1) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(0, 1);
        std::cout << "nth_root(0, 1) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(1, 1);
        std::cout << "nth_root(1, 1) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(-1, 2);
        std::cout << "nth_root(-1, 2) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(-2, 3);
        std::cout << "nth_root(-2, 3) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(6, 3);
        std::cout << "nth_root(6, 3) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(-6, 3);
        std::cout << "nth_root(-6, 3) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(2, -3);
        std::cout << "nth_root(2, -3) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(-5, 0);
        std::cout << "nth_root(-5, 0) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(5, -3);
        std::cout << "nth_root(5, -3) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(4, 2.5);
        std::cout << "nth_root(4, 2.5) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(4, 0);
        std::cout << "nth_root(4, 0) = " << actual << std::endl;
        );
        EXPECT_NO_THROW(
        actual = nth_root(6, 1);
        std::cout << "nth_root(6, 1) = " << actual << std::endl;
        );
        pass = false;
    }
    catch(std::exception &e){
        std::cerr << e.what() << std::endl;
    }
    

        // TRY HARDER
        // compare the actual value to the expected value
    /*
    try{
        double actual = nth_root(2, 1);
        double expected = 1;
        if (std::fabs(actual - expected) > 0.00005) {
            std::cout << "[FAIL] (n=2, x=1)" << std::endl;
            std::cout << "  expected nth_root(2, 1) to be " << expected << std::endl;
            std::cout << "  got " << actual << std::endl;
        } else {
            std::cout << "[PASS] (n=2, x=1)" << std::endl;
        }
    }
    catch(std::exception &e){
        std::cout << e.what() << std::endl;
    }
    */
}
