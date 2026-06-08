#ifndef POWER_VICTRON_HELPERS_HPP
#define POWER_VICTRON_HELPERS_HPP

#include <gtest/gtest.h>
#include <modbus/TCP.hpp>

namespace power_victron {

template<typename Test>
struct Helpers {
    Test& test;
    int transactionID = 0;

    Helpers(Test& test);

    void EXPECT_MODBUS_WRITE(int address, int registerID, uint16_t value);
    void EXPECT_MODBUS_WRITE_COIL(int address, int registerID, bool value);
    void EXPECT_MODBUS_READ(
        int address, bool input,
        int register_id, std::vector<uint16_t> expected_values
    );

    int allocateTransactionID();
};

template<typename Test>
Helpers<Test>::Helpers(Test& test)
    : test(test) {
}

template<typename Test>
int Helpers<Test>::allocateTransactionID() {
    return 0xAA00 | ++transactionID;
}

template<typename Test>
void Helpers<Test>::EXPECT_MODBUS_WRITE(
    int address, int registerID, uint16_t value
) {
    int transactionID = allocateTransactionID();

    uint8_t requestFrame[256];
    uint8_t* requestEnd = modbus::TCP::formatWriteRegister(
        requestFrame, transactionID, address, registerID, value
    );

    uint8_t responseFrame[256];
    uint8_t* responseEnd = modbus::TCP::formatFrame(
        responseFrame, transactionID, address, modbus::FUNCTION_WRITE_SINGLE_REGISTER,
        nullptr, nullptr
    );

    test.EXPECT_REPLY(std::vector<std::uint8_t>(requestFrame, requestEnd),
                      std::vector<std::uint8_t>(responseFrame, responseEnd));
}

template<typename Test>
void Helpers<Test>::EXPECT_MODBUS_WRITE_COIL(
    int address, int registerID, bool value
) {
    int transactionID = allocateTransactionID();

    uint8_t requestFrame[256];
    uint8_t* requestEnd = modbus::TCP::formatWriteSingleCoil(
        requestFrame, transactionID, address, registerID, value
    );

    test.EXPECT_REPLY(std::vector<std::uint8_t>(requestFrame, requestEnd),
                      std::vector<std::uint8_t>(requestFrame, requestEnd));
}

template<typename Test>
void Helpers<Test>::EXPECT_MODBUS_READ(
    int address, bool input, int start, std::vector<uint16_t> expected_values
) {
    int transactionID = allocateTransactionID();

    uint8_t requestFrame[256];
    uint8_t* requestEnd = modbus::TCP::formatReadRegisters(
        requestFrame, transactionID, address, input, start, expected_values.size()
    );

    uint8_t responseFrame[256];
    uint8_t size_in_bytes = expected_values.size() * 2;
    std::vector<uint8_t> responsePayload{ size_in_bytes };
    for (auto v : expected_values) {
        responsePayload.push_back((v >> 8) & 0xFF);
        responsePayload.push_back(v & 0xFF);
    }
    int function = input ? modbus::FUNCTION_READ_INPUT_REGISTERS :
                           modbus::FUNCTION_READ_HOLDING_REGISTERS;
    uint8_t* responseEnd = modbus::TCP::formatFrame(
        responseFrame, transactionID, address, function,
        &responsePayload[0], &responsePayload[0] + responsePayload.size()
    );

    test.EXPECT_REPLY(std::vector<std::uint8_t>(requestFrame, requestEnd),
                      std::vector<std::uint8_t>(responseFrame, responseEnd));
}

}

#endif
