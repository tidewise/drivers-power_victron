#ifndef POWER_VICTRON_DRIVER_HPP
#define POWER_VICTRON_DRIVER_HPP

#include <modbus/TCPMaster.hpp>
#include <base/Temperature.hpp>
#include <vector>
#include "BatteryData.hpp"
#include "BatteryRegisters.hpp"

namespace power_victron {

    /**
     * Driver for Victron devices using Modbus TCP
     */
    class Driver : public modbus::TCPMaster {
        int m_address;

    public:
        Driver();

        /**
         * Set the Modbus address (Unit ID) for the device
         */
        void setAddress(int address);

        BatteryData readBatteryData();
    };
}

#endif
