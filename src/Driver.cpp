#include <power_victron/Driver.hpp>

using namespace power_victron;

constexpr BatteryData::AlarmRegister BatteryData::alarm_register[];

Driver::Driver()
    : modbus::TCPMaster(252)
{
}

void Driver::setAddress(int address)
{
    m_address = address;
}

BatteryData Driver::readBatteryData()
{
    BatteryData data;
    uint32_t alarms_val = 0;
    for (const auto& ar : BatteryData::alarm_register) {
        if (readSingleRegister(m_address, true, ar.register_id) == 2) {
            alarms_val |= ar.alarm;
        }
    }
    data.alarms = alarms_val;

    {
        auto regs = readRegisters(m_address, true, BatteryRegisters::BATTERY_POWER, 2);
        data.battery_power = (static_cast<uint32_t>(regs[0]) << 16) | regs[1];
    }
    data.battery_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::BATTERY_VOLTAGE) / 100.0;
    data.starter_battery_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::STARTER_BATTERY_VOLTAGE) /
        100.0;
    data.current = readSingleRegister(m_address, true, BatteryRegisters::CURRENT) / 10.0;
    data.battery_temperature = base::Temperature::fromCelsius(
        readSingleRegister(m_address, true, BatteryRegisters::BATTERY_TEMPERATURE) /
        10.0);
    data.mid_point_voltage =
        readSingleRegister(m_address,
            true,
            BatteryRegisters::MID_POINT_VOLTAGE_OF_THE_BATTERY_BANK) /
        100.0;
    data.mid_point_deviation =
        readSingleRegister(m_address,
            true,
            BatteryRegisters::MID_POINT_DEVIATION_OF_THE_BATTERY_BANK) /
        100.0;
    data.consumed_amphours =
        readSingleRegister(m_address, true, BatteryRegisters::CONSUMED_AMPHOURS) * 10.0;
    data.state_of_charge =
        readSingleRegister(m_address, true, BatteryRegisters::STATE_OF_CHARGE) / 10.0;
    data.relay_status =
        readSingleRegister(m_address, false, BatteryRegisters::RELAY_STATUS);
    data.deepest_discharge =
        readSingleRegister(m_address, true, BatteryRegisters::DEEPEST_DISCHARGE) * 10.0;
    data.last_discharge =
        readSingleRegister(m_address, true, BatteryRegisters::LAST_DISCHARGE) * 10.0;
    data.average_discharge =
        readSingleRegister(m_address, true, BatteryRegisters::AVERAGE_DISCHARGE) * 10.0;
    data.charge_cycles =
        readSingleRegister(m_address, true, BatteryRegisters::CHARGE_CYCLES);
    data.full_discharges =
        readSingleRegister(m_address, true, BatteryRegisters::FULL_DISCHARGES);
    data.total_ah_drawn =
        readSingleRegister(m_address, true, BatteryRegisters::TOTAL_AH_DRAWN) * 10.0;
    data.minimum_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MINIMUM_VOLTAGE) / 100.0;
    data.maximum_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MAXIMUM_VOLTAGE) / 100.0;
    data.time_since_last_full_charge =
        base::Time::fromSeconds(readSingleRegister(m_address,
                                    true,
                                    BatteryRegisters::TIME_SINCE_LAST_FULL_CHARGE) /
                                0.01);
    data.automatic_syncs =
        readSingleRegister(m_address, true, BatteryRegisters::AUTOMATIC_SYNCS);
    data.low_voltage_alarms =
        readSingleRegister(m_address, true, BatteryRegisters::LOW_VOLTAGE_ALARMS);
    data.high_voltage_alarms =
        readSingleRegister(m_address, true, BatteryRegisters::HIGH_VOLTAGE_ALARMS);
    data.low_starter_voltage_alarms =
        readSingleRegister(m_address, true, BatteryRegisters::LOW_STARTER_VOLTAGE_ALARMS);
    data.high_starter_voltage_alarms = readSingleRegister(m_address,
        true,
        BatteryRegisters::HIGH_STARTER_VOLTAGE_ALARMS);
    data.minimum_starter_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MINIMUM_STARTER_VOLTAGE) /
        100.0;
    data.maximum_starter_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MAXIMUM_STARTER_VOLTAGE) /
        100.0;
    data.low_fused_voltage_alarms =
        readSingleRegister(m_address, true, BatteryRegisters::LOW_FUSED_VOLTAGE_ALARMS);
    data.high_fused_voltage_alarms =
        readSingleRegister(m_address, true, BatteryRegisters::HIGH_FUSED_VOLTAGE_ALARMS);
    data.minimum_fused_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MINIMUM_FUSED_VOLTAGE) /
        100.0;
    data.maximum_fused_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MAXIMUM_FUSED_VOLTAGE) /
        100.0;
    data.discharged_energy =
        readSingleRegister(m_address, true, BatteryRegisters::DISCHARGED_ENERGY) / 10.0;
    data.charged_energy =
        readSingleRegister(m_address, true, BatteryRegisters::CHARGED_ENERGY) / 10.0;
    data.time_to_go = base::Time::fromSeconds(
        readSingleRegister(m_address, true, BatteryRegisters::TIME_TO_GO) / 0.01);
    data.state_of_health =
        readSingleRegister(m_address, true, BatteryRegisters::STATE_OF_HEALTH) / 10.0;
    data.max_charge_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MAX_CHARGE_VOLTAGE) / 10.0;
    data.min_discharge_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::MIN_DISCHARGE_VOLTAGE) /
        10.0;
    data.max_charge_current =
        readSingleRegister(m_address, true, BatteryRegisters::MAX_CHARGE_CURRENT) / 10.0;
    data.max_discharge_current =
        readSingleRegister(m_address, true, BatteryRegisters::MAX_DISCHARGE_CURRENT) /
        10.0;
    data.capacity =
        readSingleRegister(m_address, true, BatteryRegisters::CAPACITY) / 10.0;
    data.diagnostics_errors.resize(4);
    uint16_t time_regs[] = {BatteryRegisters::DIAGNOSTICS_1ST_LAST_ERROR_TIMESTAMP,
        BatteryRegisters::DIAGNOSTICS_2ND_LAST_ERROR_TIMESTAMP,
        BatteryRegisters::DIAGNOSTICS_3RD_LAST_ERROR_TIMESTAMP,
        BatteryRegisters::DIAGNOSTICS_4TH_LAST_ERROR_TIMESTAMP};
    uint16_t error_regs[] = {BatteryRegisters::DIAGNOSTICS_1ST_LAST_ERROR,
        BatteryRegisters::DIAGNOSTICS_2ND_LAST_ERROR,
        BatteryRegisters::DIAGNOSTICS_3RD_LAST_ERROR,
        BatteryRegisters::DIAGNOSTICS_4TH_LAST_ERROR};
    for (int i = 0; i < 4; ++i) {
        auto regs = readRegisters(m_address, true, time_regs[i], 2);
        uint32_t val = (static_cast<uint32_t>(regs[0]) << 16) | regs[1];
        data.diagnostics_errors[i].time =
            base::Time::fromSeconds(static_cast<int32_t>(val));
        data.diagnostics_errors[i].error = static_cast<BatteryData::DiagnosticError>(
            readSingleRegister(m_address, true, error_regs[i]));
    }
    data.minimum_cell_temperature = base::Temperature::fromCelsius(
        readSingleRegister(m_address, true, BatteryRegisters::MINIMUM_CELL_TEMPERATURE) /
        10.0);
    data.maximum_cell_temperature = base::Temperature::fromCelsius(
        readSingleRegister(m_address, true, BatteryRegisters::MAXIMUM_CELL_TEMPERATURE) /
        10.0);
    {
        auto regs =
            readRegisters(m_address, true, BatteryRegisters::CONSUMED_AMPHOURS_2, 2);
        data.consumed_amphours_1 = (static_cast<uint32_t>(regs[0]) << 16) | regs[1];
    }
    data.state = static_cast<BatteryData::State>(
        readSingleRegister(m_address, true, BatteryRegisters::STATE));
    data.error_code = static_cast<BatteryData::DiagnosticError>(
        readSingleRegister(m_address, true, BatteryRegisters::ERROR));
    data.system_switch =
        (readSingleRegister(m_address, true, BatteryRegisters::SYSTEM_SWITCH) == 1);
    data.balancing =
        (readSingleRegister(m_address, true, BatteryRegisters::BALANCING) == 1);
    data.system_minimum_cell_voltage =
        readSingleRegister(m_address,
            true,
            BatteryRegisters::SYSTEM_MINIMUM_CELL_VOLTAGE) /
        100.0;
    data.system_maximum_cell_voltage =
        readSingleRegister(m_address,
            true,
            BatteryRegisters::SYSTEM_MAXIMUM_CELL_VOLTAGE) /
        100.0;
    data.diagnostics_shutdowns_due_to_error = readSingleRegister(m_address,
        true,
        BatteryRegisters::DIAGNOSTICS_SHUTDOWNS_DUE_TO_ERROR);
    data.historical_min_cell_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::HISTORY_MIN_CELL_VOLTAGE) /
        100.0;
    data.historical_max_cell_voltage =
        readSingleRegister(m_address, true, BatteryRegisters::HISTORY_MAX_CELL_VOLTAGE) /
        100.0;
    data.mode = static_cast<BatteryData::Mode>(
        readSingleRegister(m_address, false, BatteryRegisters::MODE));
    data.balancer_status = static_cast<BatteryData::BalancerStatus>(
        readSingleRegister(m_address, true, BatteryRegisters::BALANCER_STATUS));
    // TODO:
    // data.connection_information = "";
    return data;
}
