#include <stdint.h>

#include <bitset>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

#define NUM_TESTS 10
#define MAX_VALUE 100
#define MIN_VALUE -100
uint8_t const table_width[] = {12, 12, 35, 12};

// IEEE 754 single-precision float constants
uint8_t const width = 32U;
uint8_t const exp_width = 8U;
uint8_t const mantissa_width = width - exp_width - 1;
uint8_t const bias = 127U;

/*
 * *** STUDENTS SHOULD WRITE CODE FOR THIS FUNCTION ***
 * Students should create or add any data structures needed.
 * Students should create or add any functions or classes they may need.
 */
// Calculate decimal fraction by summing 2^(-i) for each set bit in mantissa
float calculate_mantissa_fraction(uint32_t const mantissa_bits) {
    float mantissa_fraction = 0.0f;
    float weight = 0.5f;
    for (int32_t i = mantissa_width - 1; i >= 0; --i) {
        if ((mantissa_bits >> i) & 1U) {
            mantissa_fraction += weight;
        }
        weight *= 0.5f;
    }
    return mantissa_fraction;
}

float ieee_754(uint32_t const data) {
    float value = 0.0f;
    // This will fail the tests. Students should do the proper IEEE-754 calculation per assignment
    // using the 32 bit 'data' value passed into this function.
    // Extract sign bit (bit 31): 0 = positive, 1 = negative
    uint32_t const sign_bit = (data >> 31) & 1U;

    // Extract 8-bit biased exponent (bits 23-30) and subtract bias (127)
    uint32_t const biased_exponent = (data >> mantissa_width) & 0xFFU;
    int32_t const exponent = static_cast<int32_t>(biased_exponent) - static_cast<int32_t>(bias);

    // Extract 23-bit mantissa (bits 0-22) using bitmask
    uint32_t const mantissa_bits = data & ((1U << mantissa_width) - 1U);

    // Calculate decimal fraction using modular helper function
    float const mantissa_fraction = calculate_mantissa_fraction(mantissa_bits);

    // Combine sign, normalized mantissa (1.0 + fraction), and exponent into final float value
    float const sign = (sign_bit == 1U) ? -1.0f : 1.0f;
    value = sign * (1.0f + mantissa_fraction) * pow(2.0f, exponent);

    return value;
}

/*
 * *** STUDENTS SHOULD NOT NEED TO CHANGE THE CODE BELOW. IT IS A CUSTOM TEST HARNESS. ***
 */

void header() {
    cout << left << setw(table_width[0]) << setfill(' ') << "pass/fail";
    cout << left << setw(table_width[1]) << setfill(' ') << "value";
    cout << left << setw(table_width[2]) << setfill(' ') << "bits";
    cout << left << setw(table_width[3]) << setfill(' ') << "IEEE-754" << endl;

    cout << left << setw(table_width[0]) << setfill(' ') << "--------";
    cout << left << setw(table_width[1]) << setfill(' ') << "--------";
    cout << left << setw(table_width[2]) << setfill(' ') << "--------";
    cout << left << setw(table_width[3]) << setfill(' ') << "--------" << endl;
}

void print_row(bool const test_success, float const rand_val, uint32_t const val_int, float const ieee_754_value) {
    // print results
    string const pass_fail = test_success ? "PASS" : "FAIL";
    cout << left << setw(table_width[0]) << setfill(' ') << pass_fail;
    cout << left << setw(table_width[1]) << setfill(' ') << rand_val;
    cout << left << setw(table_width[2]) << setfill(' ') << bitset<width>(val_int);
    cout << left << setw(table_width[3]) << setfill(' ') << ieee_754_value << endl;
}

template <typename T>
T rand_min_max(T const min, T const max) {
    T const rand_val =
        min + static_cast<double>(static_cast<double>(rand())) / (static_cast<double>(RAND_MAX / (max - min)));
    return rand_val;
}

bool test() {
    // the union
    union float_uint {
        float val_float;
        uint32_t val_int;
    } data;

    // print header
    header();

    // seed the random number generator
    srand(time(NULL));

    bool success = true;
    uint16_t pass = 0;
    for (size_t i = 0; i < NUM_TESTS; i++) {
        // random value
        float const rand_val = rand_min_max<float>(MIN_VALUE, MAX_VALUE);

        data.val_float = rand_val;

        // calculate using ieee_754 function
        float ieee_754_value = ieee_754(data.val_int);

        // test the results
        float const epsilon = std::numeric_limits<float>::epsilon();
        bool test_success = (abs(ieee_754_value - rand_val) < epsilon);
        if (test_success) {
            pass += 1;
        }

        // print row
        print_row(test_success, rand_val, data.val_int, ieee_754_value);
    }

    // summarize results
    cout << "-------------------------------------------" << endl;
    if (pass == NUM_TESTS) {
        cout << "SUCCESS ";
    } else {
        cout << "FAILURE ";
    }
    cout << pass << "/" << NUM_TESTS << " passed" << endl;
    cout << "-------------------------------------------" << endl;

    return success;
}

int main() {
    if (!test()) {
        return -1;
    }
    return 0;
}